/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResultItem_IsMarked(struct SPMResultItem *item, int *marked) __asm__("FUN_08082710");

int SPMResultItem_IsMarked(struct SPMResultItem *item, int *marked)
{
    int ret = 1;

    if (item == 0 || marked == 0)
        ret = 0;
    else
        *marked = item->flags >> 31;
    return ret;
}
