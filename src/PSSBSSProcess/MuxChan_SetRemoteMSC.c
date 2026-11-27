/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "muxchan.h"

void MuxChan_SetRemoteMSC(struct MuxChan *c, unsigned char msc) __asm__("FUN_0815d530");

void MuxChan_SetRemoteMSC(struct MuxChan *c, unsigned char msc)
{
    if (msc & 2)
        c->flags &= ~1;
    else
        c->flags &= ~2;
    c->msc = msc;
}
