/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "encodermgr.h"

int EncMgr_Hash(const char *name) __asm__("FUN_0809eafc");
int EncMgr_Find(struct EncoderMgr *mgr, const char *name, struct Encoder **encoder) __asm__("FUN_0809eb2c");
int EncMgr_Register(struct EncoderMgr *mgr, const char *name, const struct EncoderOps *ops, void *param)
    __asm__("FUN_0809ec60");

int EncMgr_Register(struct EncoderMgr *mgr, const char *name, const struct EncoderOps *ops, void *param)
{
    int ret = 0;
    struct Encoder *encoder = 0;

    if (mgr == 0 || name == 0 || ops == 0 || param == 0) {
        ret = 1;
    } else if (EncMgr_Find(mgr, name, &encoder) != 4) {
        ret = 8;
    } else {
        encoder = internStarRec_PAL_calloc(1, sizeof(*encoder));
        if (encoder == 0) {
            ret = 3;
        } else {
            ret = ops->init(&encoder->handle, param);
            if (ret == 0) {
                encoder->name = name;
                encoder->hash = EncMgr_Hash(name);
                encoder->ops = ops;
                encoder->next = mgr->encoders;
                if (StarRec_PAL_MutexWait(mgr->mutex) != 0) {
                    ret = 8;
                } else {
                    mgr->encoders = encoder;
                    encoder = 0;
                    if (StarRec_PAL_MutexSignal(mgr->mutex) != 0)
                        ret = 8;
                }
            }
        }
    }
    if (ret != 0 && encoder != 0) {
        if (encoder->handle != 0)
            encoder->ops->deInit(&encoder->handle);
        internStarRec_PAL_free(encoder);
    }
    return ret;
}
