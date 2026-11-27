/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

void MuxChan_SendMSCBreak(struct MuxChan *c) __asm__("FUN_0815d9bc");

void MuxChan_SendMSCBreak(struct MuxChan *c)
{
    Mux_SendMSC(c->mux->ctl, c->dlci, c->msc, 1);
}
