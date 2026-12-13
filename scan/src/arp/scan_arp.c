#include "../include/arp/fast_scan.h"
#include "../include/arp/if_setup.h"
#include "../include/arp/slow_scan.h"
#include "../include/arp/sock_setup_arp.h"
#include "../include/arp/sock_setup_ioctl.h"
#include "../include/options.h"
#include "../include/scan.h"

#include <arpa/inet.h>
#include <linux/if_packet.h>
#include <netinet/in.h>
#include <poll.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int scanArp(options_t *options) {
  char ifName[48] = {0};
  uint8_t sourceMac[6] = {0};
  uint32_t subMaskBin = 0;
  uint32_t sourceIp = 0;
  struct sockaddr_ll socket_addr = {0};

  int fdArp = settupSocket();
  if (fdArp == -1)
    return 1;

  if (options->interface) {
    if (ifNameCheck(options->ifName) == 0) {
      strcpy(ifName, options->ifName);
    } else {
      fprintf(stderr, "unable to scan this interface: check your spelling\n");
      close(fdArp);
      return 1;
    }
  } else {
    if (plsIf(ifName) == -1) {
      close(fdArp);
      return 1;
    }
  }
  int ifIndex = getIfIndex(ifName);
  if (ifIndex == -1) {
    close(fdArp);
    return 1;
  }
  int retVal = getSourceInfo(ifName, sourceMac, &sourceIp, &subMaskBin);
  if (retVal < 0) {
    close(fdArp);
    return 1;
  }

  uint32_t network = sourceIp & subMaskBin;
  uint32_t broadcast = network | ~subMaskBin;
  uint32_t startIp = network + 1;
  uint32_t endIp = 0;

  if (options->start == 1) {
    if (startIp < options->startIp || options->startIp >= broadcast) {
      fprintf(stderr, "wrong start IP: IP is out of range\n");
      close(fdArp);
      return 1;
    }
    startIp = options->startIp;
  }
  if (options->end == 1) {
    endIp = options->endIp;
    if (endIp < startIp || endIp >= broadcast) {
      fprintf(stderr, "wrong end IP: IP is out of range\n");
      close(fdArp);
      return 1;
    }
  }

  socket_addr.sll_family = AF_PACKET;
  socket_addr.sll_ifindex = ifIndex;
  socket_addr.sll_halen = ETH_ALEN;
  memset(socket_addr.sll_addr, 0xff, 6);

  uint8_t buffer[4096] = {0};

  scan_args_t args = {.endIp = endIp,
                      .startIp = startIp,
                      .broadcast = broadcast,
                      .sourceIp = sourceIp,
                      .fdArp = fdArp,
                      .options = options};

  memcpy(&args.socket_addr, &socket_addr, sizeof(socket_addr));
  memcpy(args.buffer, buffer, sizeof(buffer));
  memcpy(args.sourceMac, sourceMac, sizeof(sourceMac));

  if (options->quick == 1) {
    if (fastScan(&args) != 0) {
      close(fdArp);
      return 1;
    }
  } else {
    if (slowScan(&args) != 0) {
      close(fdArp);
      return 1;
    }
  }
  return 0;
}
