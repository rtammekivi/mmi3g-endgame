/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

void MuxCtl_Free(struct MuxCtl *x) __asm__("FUN_0815da54");

void MuxCtl_Free(struct MuxCtl *x)
{
    MuxRing_Free(&x->ring);
}
