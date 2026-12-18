/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevData_DevDataListAppend(struct SAIPDevDataList *l, struct SAIPDevData *e) __asm__("FUN_080f7cc4");

int SAIPDevData_DevDataListAppend(struct SAIPDevDataList *l, struct SAIPDevData *e)
{
    int ret = 1;

    if (l == 0)
        ret = 4;
    else {
        if (l->head == 0)
            l->head = e;
        else
            l->tail->next = e;
        l->tail = e;
        l->count++;
    }
    return ret;
}
