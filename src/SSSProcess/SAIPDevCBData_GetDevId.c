/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevCBData_GetDevId(struct SAIPDevCBData *d, const char * *v) __asm__("FUN_080f8fc2");

int SAIPDevCBData_GetDevId(struct SAIPDevCBData *d, const char * *v)
{
    int ret = 1;

    if (d == 0)
        ret = 5;
    else
        *v = d->id;
    return ret;
}
