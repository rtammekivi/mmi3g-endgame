/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "avct.h"

int avct_txKick2(struct avct_chan *c) __asm__("FUN_0821b8c0");
int avct_send2(struct avct_chan *c, struct dl *b) __asm__("FUN_0821b348");

int avct_send2(struct avct_chan *c, struct dl *b)
{
    int ret;

    if (c == 0)
        return 18;
    if (dl_contains(&avct.chans, &c->link) == 0) {
        ret = 13;
    } else if (dl_contains(&c->txq, b) != 0) {
        ret = 5;
    } else {
        ((struct avct_pkt *)b)->rsp = 1;
        dl_insertTail(&c->txq, b);
        ret = 2;
        if (c->busy == 0)
            ret = avct_txKick2(c);
    }
    return ret;
}

void avct_smClose(struct avct_sm *s)
{
    struct avct_msg m;

    if (s->state != 0) {
        s->state = 0;
        s->f0 = 0;
        m.type = 3;
        m.p = s->p;
        s->p = 0;
        s->cb(s, &m);
    }
}
