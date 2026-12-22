/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "decodermgr.h"

int DecMgr_Init(struct DecoderMgr **mgr) __asm__("FUN_0809e694");

int DecMgr_Init(struct DecoderMgr **mgr)
{
    int ret = 0;

    if (mgr == 0) {
        ret = 1;
    } else {
        *mgr = internStarRec_PAL_calloc(1, sizeof(**mgr));
        if (*mgr == 0)
            ret = 5;
        else if (StarRec_PAL_MutexInit(&(*mgr)->mutex) != 0)
            ret = 10;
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
