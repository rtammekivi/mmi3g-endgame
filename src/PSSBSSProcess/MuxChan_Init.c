/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

void MuxChan_Init(struct MuxChan *c, unsigned int maxlen) __asm__("FUN_0815d338");

void MuxChan_Init(struct MuxChan *c, unsigned int maxlen)
{
    MuxRing_Reset(&c->tx);
    MuxRing_Reset(&c->rx);
    c->maxcredits = 3;
    c->maxlen = maxlen;
    c->credits = 3;
    c->txleft = 0;
    c->txptr = 0;
    c->rxcur = 0;
    c->hiwat = ((volatile struct MuxRing *)&c->rx)->size * 7 / 10;
    c->f64 = 7;
    c->txcur = 0;
    c->lowat = ((volatile struct MuxRing *)&c->rx)->size * 4 / 10;
    c->flags = 0;
    c->msc = 12;
    c->state = 0;
}
