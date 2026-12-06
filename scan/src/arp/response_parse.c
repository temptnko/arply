#include "../include/arp/sock_setup_arp.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>

int parseResponse(uint8_t *buffer, uint32_t sourceIp, uint32_t targetIp,
                  uint8_t mac, uint8_t output, char *file) {
  struct arp_packet *arp_reply = (struct arp_packet *)buffer;
  FILE *stream = stdout;
  int opened = 0;
  if (output == 1 && file != NULL) {
    FILE *f = fopen(file, "a");
    if (!f)
      return -1;
    stream = f;
    opened = 1;
  }

  if (ntohs(arp_reply->eth.h_proto) != ETH_P_ARP)
    goto cleanup;
  if (ntohs(arp_reply->arp.oper) != ARP_REPLY)
    goto cleanup;
  if (ntohl(arp_reply->arp.tpa) != sourceIp)
    goto cleanup;
  if (targetIp != 0) {
    if (ntohl(arp_reply->arp.spa) != targetIp)
      goto cleanup;
  }
  struct in_addr a = {0};
  a.s_addr = arp_reply->arp.spa;
  fprintf(stream, "Sender IP: %s\n", inet_ntoa(a));
  if (mac == 1) {
    fprintf(stream, "Sender MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
            arp_reply->arp.sha[0], arp_reply->arp.sha[1], arp_reply->arp.sha[2],
            arp_reply->arp.sha[3], arp_reply->arp.sha[4],
            arp_reply->arp.sha[5]);
  }
  fflush(stream);
  if (opened == 1) {
    fclose(stream);
  }
  return 0;

cleanup:
  if (opened == 1) {
    fclose(stream);
  }
  return -1;
};
