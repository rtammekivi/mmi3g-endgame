/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

int MuxCtl_Init(struct MuxCtl *x, unsigned int size, void *owner) __asm__("FUN_0815d9e8");

int MuxCtl_Init(struct MuxCtl *x, unsigned int size, void *owner)
{
    int ret = 0;

    if (x == 0) {
        ret = 1;
    } else {
        StarRec_PAL_memset(x, 0, sizeof(struct MuxCtl));
        x->owner = owner;
        if (MuxRing_Alloc(&x->ring, size) != 1) {
            ret = 5;
        } else {
            x->f28 = 0;
            x->f30 = 0;
            x->hdrp = x->hdr;
            x->f2c = 7;
        }
    }
    return ret;
}
