/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevData_DevDataGetNext(struct SAIPDevData *p, struct SAIPDevData * *v) __asm__("FUN_080f84a4");

int SAIPDevData_DevDataGetNext(struct SAIPDevData *p, struct SAIPDevData * *v)
{
    int ret = 1;

    if (p == 0 || v == 0)
        ret = 4;
    else
        *v = p->next;
    return ret;
}
