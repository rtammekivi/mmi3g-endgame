/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPSrcData_Append(void *list, void *src) __asm__("FUN_0809aa4a");

int SAIPDevCBData_AddSrc(struct SAIPDevCBData *d, void *src) __asm__("FUN_080f9278");

int SAIPDevCBData_AddSrc(struct SAIPDevCBData *d, void *src)
{
    int ret = 1;

    if (d == 0 || src == 0)
        ret = 4;
    else if (d->srcList == 0)
        d->srcList = src;
    else
        ret = SAIPSrcData_Append(d->srcList, src);
    return ret;
}
