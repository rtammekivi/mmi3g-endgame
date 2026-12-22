/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_CompareFlags(struct SPMResultItem **a, struct SPMResultItem **b) __asm__("FUN_0808287c");

int SPMResult_CompareFlags(struct SPMResultItem **a, struct SPMResultItem **b)
{
    if (a == 0 || b == 0)
        return 0;
    if ((unsigned)(*a)->flags < (unsigned)(*b)->flags)
        return -1;
    if ((*a)->flags == (*b)->flags)
        return 0;
    return 1;
}
