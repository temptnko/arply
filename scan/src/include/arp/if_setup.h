#ifndef IF_SETUP_H
#define IF_SETUP_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

int plsIf(char buf[48]);
int getIfIndex(char *ifName);
int ifNameCheck(char *ifName);

#ifdef __cplusplus
}
#endif

#endif
