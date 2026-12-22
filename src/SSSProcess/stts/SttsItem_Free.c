/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsItem_Free(struct SttsItem **item)
{
    int ret = 0;
    struct SttsItem *p;

    if (item == 0) {
        ret = 1;
    } else {
        p = *item;
        if (p != 0) {
            if (p->name != 0 && dynstring_deInit(&p->name) != 0)
                ret = 1;
            if (p->value != 0 && dynstring_deInit(&p->value) != 0)
                ret = 1;
            internStarRec_PAL_free(*item);
            *item = 0;
        }
    }
    return ret;
}

