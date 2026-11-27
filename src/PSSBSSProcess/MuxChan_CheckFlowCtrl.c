/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
#include "muxchan.h"

void MuxChan_CheckFlowCtrl(struct MuxChan *c) __asm__("FUN_0815d490");

void MuxChan_CheckFlowCtrl(struct MuxChan *c)
{
    struct MuxRing *rx = &c->rx;

    if (rx->count >= c->hiwat) {
        if (!(c->msc & 2) || (c->flags & 2)) {
            if ((c->flags & 1) != 1) {
                c->flags |= 1;
                Mux_SendMSC(c->mux->ctl, c->dlci, c->msc | 2, 0);
            }
        }
    } else if (rx->count <= c->lowat) {
        if ((c->msc & 2) || (c->flags & 1)) {
            if (!(c->flags & 2)) {
                c->flags |= 2;
                Mux_SendMSC(c->mux->ctl, c->dlci, c->msc & ~2, 0);
            }
        }
    }
}
