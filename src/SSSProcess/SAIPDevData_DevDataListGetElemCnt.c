/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevData_DevDataListGetElemCnt(struct SAIPDevDataList *p, unsigned int *v) __asm__("FUN_080f8428");

int SAIPDevData_DevDataListGetElemCnt(struct SAIPDevDataList *p, unsigned int *v)
{
    int ret = 1;

    if (p == 0 || v == 0)
        ret = 4;
    else
        *v = p->count;
    return ret;
}
