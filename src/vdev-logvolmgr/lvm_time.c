#include <time.h>
#include "lvm_util.h"

int lvm_time_ms(void)
{
    struct timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0)
        return -1;
    return ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}
