/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_CompareStrings(struct SPMResultItem **a, struct SPMResultItem **b) __asm__("FUN_080828e4");

int SPMResult_CompareStrings(struct SPMResultItem **a, struct SPMResultItem **b)
{
    if (a == 0 || b == 0)
        return 0;
    StarRec_PAL_strcmp((*a)->strings[1], (*b)->strings[1]);
}
