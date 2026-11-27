/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

int MuxChan_BuildUIHFrame(struct MuxChan *c, unsigned char *out, int *outlen) __asm__("FUN_0815d3cc");

int MuxChan_Transmit(struct MuxChan *c, unsigned char *out, int *outlen) __asm__("FUN_0815d6c8");

int MuxChan_Transmit(struct MuxChan *c, unsigned char *out, int *outlen)
{
    int ret = 1;
    struct MuxBuf *b;
    struct MuxBuf *p;
    struct MuxBuf *nx;
    unsigned int n;

    if ((c->txcur != 0 || c->txbufs.next != (struct MuxBuf *)&c->txbufs || c->tx.empty == 0) && c->f64 == 5) {
        if (c->txcur == 0 && c->txbufs.next != (struct MuxBuf *)&c->txbufs) {
            b = c->txbufs.prev;
            p = b->prev;
            nx = b->next;
            c->txcur = b;
            p->next = nx;
            b->next->prev = p;
            b->next = b;
            b->prev = b;
            c->txleft = b->len;
            c->txptr = b->data;
        }
        if (c->txcur != 0) {
            n = MuxRing_Write(&c->tx, c->txptr, c->txleft);
            c->txleft -= n;
            c->txptr += n;
            if (c->txleft == 0) {
                c->txcur->f10 = 0;
                MuxChan_FreeBuf(c->txcur);
                c->txcur = 0;
                c->txleft = 0;
            }
        }
        if (!(c->state & 2)) {
            if (c->credits != 0) {
                if (MuxChan_BuildUIHFrame(c, out, outlen) == 1) {
                    c->credits--;
                    ret = 0;
                }
            } else {
                c->credits = c->maxcredits;
                ret = 2;
            }
        }
        if (ret != 0)
            *outlen = 0;
    }
    return ret;
}
