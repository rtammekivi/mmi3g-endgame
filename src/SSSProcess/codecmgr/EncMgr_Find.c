/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "encodermgr.h"

int EncMgr_Hash(const char *name) __asm__("FUN_0809eafc");
int EncMgr_Find(struct EncoderMgr *mgr, const char *name, struct Encoder **encoder) __asm__("FUN_0809eb2c");

int EncMgr_Find(struct EncoderMgr *mgr, const char *name, struct Encoder **encoder)
{
    int ret = 4;
    struct Encoder *p = 0;
    int hash;

    if (mgr == 0 || name == 0 || encoder == 0) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(mgr->mutex) != 0) {
        ret = 8;
    } else {
        hash = EncMgr_Hash(name);
        *encoder = 0;
        p = mgr->encoders;
        while (p != 0 && ret != 0) {
            if (p->hash == hash && StarRec_PAL_strcmp(p->name, name) == 0) {
                *encoder = p;
                ret = 0;
            }
            if (ret != 0)
                p = p->next;
        }
        if (StarRec_PAL_MutexSignal(mgr->mutex) != 0)
            ret = 8;
    }
    return ret;
}
