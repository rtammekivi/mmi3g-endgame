/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SaopDataCb_Destroy(struct SaopCb **pc) __asm__("FUN_080f7a64");

int SaopDataCb_Destroy(struct SaopCb **pc)
{
    int ret = 0;

    if (pc == 0 || *pc == 0)
        ret = 3;
    else {
        internStarRec_PAL_free(*pc);
        *pc = 0;
    }
    return ret;
}
