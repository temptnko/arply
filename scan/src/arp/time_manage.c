#include <time.h>

long long nowMs(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);

  long long sec = (long long)ts.tv_sec * 1000LL;
  long long ms = ts.tv_nsec / 1000000LL;

  return sec + ms;
}
