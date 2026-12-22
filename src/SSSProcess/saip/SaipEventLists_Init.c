/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SaipEventLists_Init(struct SaipEventLists **out, void *a, void *b)
{
    int ret = 1;
    struct SaipEventLists *lists;

    if (out == 0)
        ret = 4;
    else {
        lists = internStarRec_PAL_calloc(1, sizeof(*lists));
        if (lists == 0)
            ret = 3;
        else {
            lists->f4 = b;
            lists->f0 = a;
            *out = lists;
        }
    }
    return ret;
}
