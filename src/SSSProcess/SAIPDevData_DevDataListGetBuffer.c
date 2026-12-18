/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevData_DevDataListGetBuffer(struct SAIPDevDataList *l, struct SAIPDevData **v) __asm__("FUN_080f8474");

int SAIPDevData_DevDataListGetBuffer(struct SAIPDevDataList *l, struct SAIPDevData **v)
{
    int ret = 1;

    if (l == 0 || v == 0)
        ret = 4;
    else if (l->head == 0)
        ret = 3;
    else
        *v = l->head;
    return ret;
}
