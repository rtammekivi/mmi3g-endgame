/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevCBData_GetF36(struct SAIPDevCBData *d, void * *v) __asm__("FUN_080f9302");

int SAIPDevCBData_GetF36(struct SAIPDevCBData *d, void * *v)
{
    int ret = 1;

    if (d == 0 || v == 0)
        ret = 4;
    else
        *v = d->f36;
    return ret;
}
