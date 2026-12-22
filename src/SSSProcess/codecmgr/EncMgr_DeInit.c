/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "encodermgr.h"

int EncMgr_DeInit(struct EncoderMgr **mgr) __asm__("FUN_0809ef04");

int EncMgr_DeInit(struct EncoderMgr **mgr)
{
    int ret = 0;
    struct Encoder *encoder;

    if (mgr == 0 || *mgr == 0) {
        ret = 1;
    } else {
        while ((*mgr)->encoders != 0 && ret == 0) {
            encoder = (*mgr)->encoders;
            ret = encoder->ops->deInit(&encoder->handle);
            if (ret == 0) {
                (*mgr)->encoders = (*mgr)->encoders->next;
                internStarRec_PAL_free(encoder);
            }
        }
        if (ret == 0) {
            if (StarRec_PAL_MutexDeInit(&(*mgr)->mutex) != 0) {
                ret = 8;
            } else {
                internStarRec_PAL_free(*mgr);
                *mgr = 0;
            }
        }
    }
    return ret;
}
