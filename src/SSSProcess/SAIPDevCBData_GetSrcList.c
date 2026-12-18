/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevCBData_GetSrcList(struct SAIPDevCBData *d, void * *v) __asm__("FUN_080f92b4");

int SAIPDevCBData_GetSrcList(struct SAIPDevCBData *d, void * *v)
{
    int ret = 1;

    if (d == 0 || v == 0)
        ret = 4;
    else
        *v = d->srcList;
    return ret;
}
