/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevCBData_GetSampleSize(struct SAIPDevCBData *d, int *v) __asm__("FUN_080f9396");

int SAIPDevCBData_GetSampleSize(struct SAIPDevCBData *d, int *v)
{
    int ret = 1;

    if (d == 0)
        ret = 4;
    else
        *v = d->sampleSize;
    return ret;
}
