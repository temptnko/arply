#ifndef OPTIONS_H
#define OPTIONS_H


#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

  typedef struct {
    uint8_t arp;
    uint8_t recursive;
    uint8_t mac;
    uint8_t output;
    char *file;
    uint8_t interface;
    char *ifName;
    uint8_t start;
    uint32_t startIp;
    uint8_t end;
    uint32_t endIp;
  } options_t;


#ifdef __cplusplus
}
#endif 

#endif
