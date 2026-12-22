/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPSrcData_Append(struct SAIPSrcData *list, struct SAIPSrcData *src)
{
    int ret = 1;
    struct SAIPSrcData *next;

    if (list == 0 || src == 0)
        ret = 4;
    else {
        while ((next = list->next) != 0)
            list = next;
        list->next = src;
        src->next = 0;
    }
    return ret;
}
