#include "../include/arp/sock_setup_arp.h"
#include "../include/scan.h"
#include "../include/time_manage.h"

#include <arpa/inet.h>
#include <errno.h>
#include <poll.h>
#include <stdio.h>
#include <sys/socket.h>

int slowScan(scan_args_t *args) {
  for (uint32_t ip = args->startIp; ip < args->broadcast; ip++) {
    if (ip == args->sourceIp)
      continue;

    struct arp_packet frame = buildFrame(args->sourceMac, args->sourceIp, ip);
    ssize_t bytesSent = sendto(args->fdArp, &frame, sizeof(frame), 0,
                               (struct sockaddr *)&args->socket_addr,
                               sizeof(args->socket_addr));
    if (bytesSent <= 0) {
      perror("sendto failed");
      return 1;
    }
    struct in_addr a = {0};
    a.s_addr = htonl(ip);

    if (args->options->recursive == 1) {
      printf("sent to: %s\n", inet_ntoa(a));
    }
    long long deadline = nowMs() + 300;
    while (1) {
      long long timeLeft = deadline - nowMs();
      if (timeLeft <= 0) {
        break;
      }

      struct pollfd pfd = {0};
      pfd.fd = args->fdArp;
      pfd.events = POLLIN;

      int ready = poll(&pfd, 1, (int)timeLeft);
      if (ready < 0) {
        if (errno == EINTR) {
          continue;
        } else {
          perror("poll failed");
          return 1;
        }
      }
      if (ready == 0)
        break;
      if (pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) {
        fprintf(stderr, "poll reported error");
        return 1;
      }

      if (pfd.revents & POLLIN) {
        ssize_t bytesRecv = recvfrom(args->fdArp, args->buffer,
                                     sizeof(args->buffer), 0, NULL, NULL);
        if (bytesRecv < 0) {
          if (errno == EINTR) {
            continue;
          } else {
            perror("recvfrom failed");
            return 1;
          }
        }
        if ((size_t)bytesRecv < sizeof(struct arp_packet)) {
          continue;
        }

        if (parseResponse(args->buffer, args->sourceIp, ip, args->options->mac,
                          args->options->output, args->options->file) == -1) {
          continue;
        }
        break;
      }
    }
    if (ip == htonl(args->endIp)) {
      return 0;
    }
  }
  return 0;
}
