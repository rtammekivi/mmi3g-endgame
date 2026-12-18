/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevCBData_SetCaptureMode(struct SAIPDevCBData *d, int v) __asm__("FUN_080f907e");

int SAIPDevCBData_SetCaptureMode(struct SAIPDevCBData *d, int v)
{
    int ret = 1;

    if (d == 0)
        ret = 5;
    else
        d->captureMode = v;
    return ret;
}
