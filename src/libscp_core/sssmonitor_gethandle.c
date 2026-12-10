#include "scp.h"

extern void *sssMonitor __asm__("d_00059c4c") __attribute__((visibility("hidden")));

int sSSSMonitor_GetHandle(void **out) __asm__("FUN_0001ef2c");

int sSSSMonitor_GetHandle(void **out)
{
    int ret = 0;

    if (out == NULL) {
        ret = 2;
    } else if (sssMonitor == NULL) {
        ret = 1;
    } else {
        *out = sssMonitor;
    }
    return ret;
}
