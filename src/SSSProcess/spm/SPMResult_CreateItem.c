/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

void *internStarRec_PAL_calloc(unsigned count, unsigned size);
int SPMResult_CreateItem(struct SPMResultItem **item, int columns) __asm__("FUN_08082608");

int SPMResult_CreateItem(struct SPMResultItem **item, int columns)
{
    int ret;

    if (item == 0 || columns <= 0) {
        ret = 0;
    } else {
        *item = internStarRec_PAL_calloc(1, 24);
        if (*item == 0) {
            ret = 0;
        } else {
            (*item)->next = 0;
            (*item)->f16 = 0;
            (*item)->flags = 0;
            (*item)->index = 0;
            (*item)->f8 = 0;
            (*item)->strings = internStarRec_PAL_calloc(columns, 4);
            ret = 1;
            if ((*item)->strings == 0)
                ret = 0;
        }
    }
    return ret;
}
