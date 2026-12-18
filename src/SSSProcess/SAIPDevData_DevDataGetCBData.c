/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevData_DevDataGetCBData(struct SAIPDevData *p, struct SAIPDevCBData * *v) __asm__("FUN_080f844e");

int SAIPDevData_DevDataGetCBData(struct SAIPDevData *p, struct SAIPDevCBData * *v)
{
    int ret = 1;

    if (p == 0 || v == 0)
        ret = 4;
    else
        *v = p->cb;
    return ret;
}
