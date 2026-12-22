/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SaipEventLists_SendParams(struct SaipEventLists *lists, struct Saip *saip, int mode, unsigned int active)
    __asm__("FUN_0809b3dc");

int SaipEventLists_SendParams(struct SaipEventLists *lists, struct Saip *saip, int mode, unsigned int active)
{
    int ret = 1;

    if (lists == 0 || saip == 0)
        ret = 3;
    else {
        switch (mode) {
        case 0:
            if (active > 1 && SaipEventLists_SendSSEParamEvents(lists, saip, 0) != 1)
                ret = 3;
            break;
        case 1:
            ret = 10;
            break;
        default:
            ret = 3;
            break;
        }
    }
    return ret;
}
