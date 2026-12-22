/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "encodermgr.h"

int EncMgr_Find(struct EncoderMgr *mgr, const char *name, struct Encoder **encoder) __asm__("FUN_0809eb2c");
int EncMgr_Open(struct EncoderMgr *mgr, const char *name, void *a, void *b, void *c) __asm__("FUN_0809ed4c");

int EncMgr_Open(struct EncoderMgr *mgr, const char *name, void *a, void *b, void *c)
{
    int ret = 0;
    struct Encoder *encoder = 0;

    if (mgr == 0 || name == 0) {
        ret = 1;
    } else {
        ret = EncMgr_Find(mgr, name, &encoder);
        if (ret == 0)
            ret = encoder->ops->open(encoder->handle, a, b, c);
    }
    return ret;
}
