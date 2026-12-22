/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "decodermgr.h"

int DecMgr_DeInit(struct DecoderMgr **mgr) __asm__("FUN_0809ea68");

int DecMgr_DeInit(struct DecoderMgr **mgr)
{
    int ret = 0;
    struct Decoder *decoder;

    if (mgr == 0 || *mgr == 0) {
        ret = 1;
    } else {
        while ((*mgr)->decoders != 0 && ret == 0) {
            decoder = (*mgr)->decoders;
            ret = decoder->ops->deInit(&decoder->handle);
            if (ret == 0) {
                (*mgr)->decoders = (*mgr)->decoders->next;
                internStarRec_PAL_free(decoder);
            }
        }
        if (ret == 0) {
            if (StarRec_PAL_MutexDeInit(&(*mgr)->mutex) != 0) {
                ret = 10;
            } else {
                internStarRec_PAL_free(*mgr);
                *mgr = 0;
            }
        }
    }
    return ret;
}
