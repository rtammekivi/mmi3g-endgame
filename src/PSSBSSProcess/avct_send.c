/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avct.h"

int avct_txKick(struct avct_chan *c) __asm__("FUN_0821b7d8");
int avct_send(struct avct_chan *c, struct dl *b) __asm__("FUN_0821b2cc");

int avct_send(struct avct_chan *c, struct dl *b)
{
    int ret = 13;

    if (c == 0)
        return 18;
    if (dl_contains(&avct.chans, &c->link) != 0) {
        if (dl_contains(&c->txq, b) != 0)
            ret = 5;
        else {
            ret = 2;
            ((struct avct_pkt *)b)->rsp = 0;
            dl_insertTail(&c->txq, b);
            if (c->busy == 0)
                ret = avct_txKick(c);
        }
    }
    return ret;
}

