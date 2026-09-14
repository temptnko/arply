#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdint.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include "arp/if_setup.h"

int getIfIndex(char *ifName){
  int index = if_nametoindex(ifName);
  if(index == 0){
    perror("if_nametoindex");
    return -1;
  }
  return index;
}

int plsIf(char buf[48]){
  struct ifaddrs *ifaddr = {0};
  int family;

  if(getifaddrs(&ifaddr) == -1){
    perror("getifaddrs");
    return -1;
  }

  for(struct ifaddrs *ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next){
    if(ifa->ifa_addr == NULL)continue;
    family = ifa->ifa_addr->sa_family;
    if(family != AF_INET)continue;
    if(strcmp(ifa->ifa_name, "lo") && !strstr(ifa->ifa_name, "vif")){
      strcpy(buf, ifa->ifa_name);
    }
  }

  freeifaddrs(ifaddr);
  return 0;
}
