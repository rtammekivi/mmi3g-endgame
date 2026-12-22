/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "decodermgr.h"

int DecMgr_Find(struct DecoderMgr *mgr, const char *name, struct Decoder **decoder) __asm__("FUN_0809e5e4");
int DecMgr_GetParam(struct DecoderMgr *mgr, const char *name, void *a, void *b) __asm__("FUN_0809e9a0");

int DecMgr_GetParam(struct DecoderMgr *mgr, const char *name, void *a, void *b)
{
    int ret = 0;
    struct Decoder *decoder = 0;

    if (mgr == 0 || name == 0 || a == 0 || b == 0) {
        ret = 1;
    } else {
        ret = DecMgr_Find(mgr, name, &decoder);
        if (ret == 0)
            ret = decoder->ops->getParam(decoder->handle, a, b);
    }
    return ret;
}
