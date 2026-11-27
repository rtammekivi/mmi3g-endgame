/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

void MuxChan_DrainRx(struct MuxChan *c) __asm__("FUN_0815d5c0");

void MuxChan_DrainRx(struct MuxChan *c)
{
    struct MuxBuf *b;
    struct MuxBuf *p;
    struct MuxBuf *nx;
    int n;

    do {
        if (c->rxcur == 0) {
            if (c->rxbufs.next == (struct MuxBuf *)&c->rxbufs)
                return;
            b = c->rxbufs.prev;
            p = b->prev;
            nx = b->next;
            c->rxcur = b;
            p->next = nx;
            b->next->prev = p;
            b->next = b;
            b->prev = b;
        }
        n = MuxRing_Read(&c->rx, c->rxcur->data, c->rxcur->len);
        MuxChan_CheckFlowCtrl(c);
        c->rxcur->f10 = 0;
        c->rxcur->len = n;
        MuxChan_FreeBuf(c->rxcur);
        c->rxcur = 0;
    } while (n != 0);
}
