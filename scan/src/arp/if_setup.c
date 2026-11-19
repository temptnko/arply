#include "../include/arp/if_setup.h"
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int getIfIndex(char *ifName) {
  int index = if_nametoindex(ifName);
  if (index == 0) {
    perror("if_nametoindex");
    return -1;
  }
  return index;
}

int plsIf(char buf[48]) {
  struct ifaddrs *ifaddr = {0};
  int family = 0;

  if (getifaddrs(&ifaddr) == -1) {
    perror("getifaddrs");
    return -1;
  }

  for (struct ifaddrs *ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next) {
    if (ifa->ifa_addr == NULL)
      continue;
    family = ifa->ifa_addr->sa_family;
    if (family != AF_INET)
      continue;
    if (strcmp(ifa->ifa_name, "lo") && !strstr(ifa->ifa_name, "vif")) {
      strcpy(buf, ifa->ifa_name);
    }
  }

  freeifaddrs(ifaddr);
  return 0;
}

int ifNameCheck(char *ifName) {
  struct ifaddrs *ifaddr = {0};
  int family = 0;

  if (getifaddrs(&ifaddr) == -1) {
    perror("getifaddrs");
    return -1;
  }

  for (struct ifaddrs *ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next) {
    if (ifa->ifa_addr == NULL)
      continue;
    family = ifa->ifa_addr->sa_family;
    if (family != AF_INET)
      continue;
    if (strcmp(ifa->ifa_name, "lo") != 0 && !strstr(ifa->ifa_name, "vif")) {
      if (strcmp(ifName, ifa->ifa_name)) {
        freeifaddrs(ifaddr);
        return 0;
      }
    }
  }

  freeifaddrs(ifaddr);
  return -1;
}
