/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "encodermgr.h"

int EncMgr_Init(struct EncoderMgr **mgr) __asm__("FUN_0809ebe0");

int EncMgr_Init(struct EncoderMgr **mgr)
{
    int ret = 0;

    if (mgr == 0) {
        ret = 1;
    } else {
        *mgr = internStarRec_PAL_calloc(1, sizeof(**mgr));
        if (*mgr == 0)
            ret = 3;
        else if (StarRec_PAL_MutexInit(&(*mgr)->mutex) != 0)
            ret = 8;
    }
    if (ret != 0 && mgr != 0) {
        if (*mgr != 0) {
            if ((*mgr)->mutex != 0)
                StarRec_PAL_MutexDeInit(&(*mgr)->mutex);
            internStarRec_PAL_free(*mgr);
            *mgr = 0;
        }
    }
    return ret;
}
