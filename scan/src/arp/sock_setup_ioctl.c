#include <arpa/inet.h>
#include <net/if.h>
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>

int getSourceInfo(char *ifName, uint8_t sha[6], uint32_t *sourceIp,
                  uint32_t *subMask) {
  int fd = socket(AF_INET, SOCK_DGRAM, 0);
  if (fd == -1) {
    perror("socket");
    return -1;
  }
  struct ifreq ifr = {0};

  strncpy(ifr.ifr_name, ifName, IFNAMSIZ - 1);
  ifr.ifr_name[IFNAMSIZ - 1] = '\0';

  if (ioctl(fd, SIOCGIFHWADDR, &ifr) < 0) {
    perror("ioctl (SIOCGIFHWADDR) failed");
    close(fd);
    return -1;
  }

  memcpy(sha, ifr.ifr_hwaddr.sa_data, 6);

  if (ioctl(fd, SIOCGIFNETMASK, &ifr) < 0) {
    perror("ioctl (SIOCGIFNETMASK) failed");
    close(fd);
    return -1;
  }

  struct sockaddr_in *sub = (struct sockaddr_in *)&ifr.ifr_netmask;
  *subMask = ntohl(sub->sin_addr.s_addr);

  if (ioctl(fd, SIOCGIFADDR, &ifr) < 0) {
    perror("ioctl (SIOCGIFADDR) failed");
    close(fd);
    return -1;
  }

  struct sockaddr_in *ip = (struct sockaddr_in *)&ifr.ifr_addr;
  *sourceIp = ntohl(ip->sin_addr.s_addr);
  struct in_addr a = {0};
  a.s_addr = htonl(*sourceIp);
  printf("shit i fetched: %s\n", inet_ntoa(a));

  close(fd);
  return 0;
}
