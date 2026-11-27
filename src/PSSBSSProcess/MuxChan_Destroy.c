/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

void MuxChan_Destroy(struct MuxChan **pc)
{
    struct MuxChan *c = *pc;
    struct MuxBuf *b;

    b = c->rxcur;
    if (b != 0) {
        b->f10 = 3;
        c->rxcur = 0;
        MuxChan_FreeBuf(b);
    }
    b = c->txcur;
    if (b != 0) {
        b->f10 = 3;
        b->len -= c->txleft;
        c->txleft = 0;
        c->txcur = 0;
        MuxChan_FreeBuf(b);
    }
    MuxList_Flush(&c->txbufs);
    MuxList_Flush(&c->rxbufs);
    MuxRing_Free(&c->tx);
    MuxRing_Free(&c->rx);
    internStarRec_PAL_free(*pc);
    *pc = 0;
}
