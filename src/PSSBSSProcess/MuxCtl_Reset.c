/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

void MuxCtl_Reset(struct MuxCtl *x) __asm__("FUN_0815da6c");

void MuxCtl_Reset(struct MuxCtl *x)
{
    MuxRing_Reset(&x->ring);
    x->f2c = 7;
    MuxParser_Reset((char *)x->owner + 32);
    x->f30 = 0;
    x->f34 = 0;
    x->hdrlen = 0;
}
