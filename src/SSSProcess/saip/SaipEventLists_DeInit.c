/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SaipEventLists_DeInit(struct SaipEventLists **lists)
{
    int ret = 1;
    unsigned int i = 0;

    if (lists == 0)
        ret = 3;
    else if (*lists != 0) {
        for (i = 0; i <= 1; i++) {
            if (SaipEventLists_Clear(*lists, i) != 1)
                ret = 3;
        }
        internStarRec_PAL_free(*lists);
        *lists = 0;
    }
    return ret;
}
