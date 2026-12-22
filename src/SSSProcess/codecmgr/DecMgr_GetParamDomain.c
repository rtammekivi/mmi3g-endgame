/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "decodermgr.h"

int DecMgr_Find(struct DecoderMgr *mgr, const char *name, struct Decoder **decoder) __asm__("FUN_0809e5e4");
int DecMgr_GetParamDomain(struct DecoderMgr *mgr, const char *name, void *a, void *b, void *c) __asm__("FUN_0809ea00");

int DecMgr_GetParamDomain(struct DecoderMgr *mgr, const char *name, void *a, void *b, void *c)
{
    int ret = 0;
    struct Decoder *decoder = 0;

    if (mgr == 0 || name == 0 || a == 0 || c == 0) {
        ret = 1;
    } else {
        ret = DecMgr_Find(mgr, name, &decoder);
        if (ret == 0)
            ret = decoder->ops->getParamDomain(decoder->handle, a, b, c);
    }
    return ret;
}
