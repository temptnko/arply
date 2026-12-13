#include "include/arp/scan_arp.h"
#include "include/options.h"
#include <arpa/inet.h>
#include <bits/getopt_core.h>
#include <getopt.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

void printError(char *error) {
  fprintf(stderr, "%s\n", error);
  printf("For help use -h or --help flag\n");
}

void printUsage(void) {
  fprintf(
      stdout,
      "Usage: sudo arply [flags]\n"
      "Flags:\n"
      "  -h,                  --help                    show help\n"
      "  -r,                  --recursive               see each sent request\n"
      "  -m,                  --mac                     get each device mac\n"
      "  -Q,                  --quick                   does a quick but loud "
      "scan"
      "addr (auto adds arp protocol)\n"
      "  -I <interface name>, --interface              specify interface to "
      "scan\n"
      "  -o <file>,           --output                 specify a output "
      "destination file\n"
      "  --start <IPv4 adsdress>                       from which IP to start "
      "(IPv4)\n"
      "  --end <IPv4 address>                          what IP to end on "
      "(IPv4)\n");
}

enum { OPTION_START = 100, OPTION_END = 101 };

static struct option longOptions[] = {
    {"help", no_argument, 0, 'h'},
    {"recursive", no_argument, 0, 'r'},
    {"mac", no_argument, 0, 'm'},
    {"quick", no_argument, 0, 'Q'},
    {"interface", required_argument, 0, 'I'},
    {"output", required_argument, 0, 'o'},
    {"start", required_argument, 0, OPTION_START},
    {"end", required_argument, 0, OPTION_END},
    {0, 0, 0, 0}};

bool validIp(char *ip, uint32_t *validatedIp) {
  struct in_addr addr = {0};
  if (inet_pton(AF_INET, ip, &addr) != 1) {
    return false;
  }
  *validatedIp = ntohl(addr.s_addr);
  return true;
}

int main(int argc, char *argv[]) {
  int optionVal;
  uint32_t validatedIp;
  options_t options = {0};

  while ((optionVal = getopt_long(argc, argv, "hrmQI:o:", longOptions, NULL)) !=
         -1) {
    switch (optionVal) {
    case 'h':
      printUsage();
      return 0;
    case 'r':
      options.recursive = 1;
      break;
    case 'm':
      options.mac = 1;
      break;
    case 'Q':
      options.quick = 1;
      break;
    case 'o':
      options.output = 1;
      options.file = optarg;
      if (options.file == NULL) {
        printError("specify output file\n");
        return 1;
      }
      break;
    case 'I':
      options.interface = 1;
      options.ifName = optarg;
      if (options.ifName == NULL) {
        printError("specify interface\n");
        return 1;
      }
      break;
    case OPTION_START:
      options.start = 1;
      if (optarg == NULL) {
        printError("specify ip to start from\n");
        return 1;
      }
      if (!validIp(optarg, &validatedIp)) {
        printError("wrong ip format");
        return 1;
      }
      options.startIp = validatedIp;
      break;
    case OPTION_END:
      options.end = 1;
      if (optarg == NULL) {
        printError("specify ip to end at\n");
        return 1;
      }
      if (!validIp(optarg, &validatedIp)) {
        printError("wrong ip format");
        return 1;
      }
      options.endIp = validatedIp;
      break;
    default:
      return 1;
    }
  }

  if (scanArp(&options) != 0) {
    return 1;
  }
  return 0;
}
