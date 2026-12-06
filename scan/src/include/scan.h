#ifndef SCAN_H
#define SCAN_H

#include "options.h"
#include <linux/if_packet.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  uint32_t sourceIp;
  uint32_t startIp;
  uint32_t broadcast;
  uint32_t endIp;
  uint8_t sourceMac[6];
  int fdArp;
  options_t *options;
  struct sockaddr_ll socket_addr;
  uint8_t buffer[4096];
} scan_args_t;

#ifdef __cplusplus
}
#endif

#endif
