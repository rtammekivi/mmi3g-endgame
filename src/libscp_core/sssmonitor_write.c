#include "scp.h"

extern void *sssMonitor __asm__("d_00059c4c") __attribute__((visibility("hidden")));

int sSSSMonitor_Write(int type, void *a, void *b, void *c, int d, int e, int f, int g) __asm__("FUN_0001f7c0");

int SSSMonitor_Write(void *a, void *b, void *c, int d, int e, int f, int g)
{
    int ret = 0;

    if (sssMonitor == NULL) {
        ret = 1;
    } else if (a == NULL) {
        ret = 2;
    } else {
        ret = sSSSMonitor_Write(1, a, b, c, d, e, f, g);
    }
    return ret;
}
