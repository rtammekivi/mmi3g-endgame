/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevData_DevDataListInit(struct SAIPDevDataList **out, const char *name) __asm__("FUN_080f8320");

int SAIPDevData_DevDataListInit(struct SAIPDevDataList **out, const char *name)
{
    int ret = 1;
    struct SAIPDevDataList *l;
    struct SAIPDevDataList **o = out;

    if (out == 0)
        ret = 4;
    else {
        l = internStarRec_PAL_malloc(sizeof(*l));
        if (l == 0)
            ret = 2;
        else {
            l->name = name;
            l->count = 0;
            l->head = 0;
            l->tail = 0;
        }
        *o = l;
    }
    return ret;
}
