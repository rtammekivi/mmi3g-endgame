/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "decodermgr.h"

int DecMgr_Hash(const char *name) __asm__("FUN_0809e5b4");
int DecMgr_Find(struct DecoderMgr *mgr, const char *name, struct Decoder **decoder) __asm__("FUN_0809e5e4");

int DecMgr_Find(struct DecoderMgr *mgr, const char *name, struct Decoder **decoder)
{
    int ret = 6;
    struct Decoder *p = 0;
    int hash;

    if (mgr == 0 || name == 0 || decoder == 0) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(mgr->mutex) != 0) {
        ret = 10;
    } else {
        hash = DecMgr_Hash(name);
        *decoder = 0;
        p = mgr->decoders;
        while (p != 0 && ret != 0) {
            if (p->hash == hash && StarRec_PAL_strcmp(p->name, name) == 0) {
                *decoder = p;
                ret = 0;
            } else {
                p = p->next;
            }
        }
        if (StarRec_PAL_MutexSignal(mgr->mutex) != 0)
            ret = 10;
    }
    return ret;
}
