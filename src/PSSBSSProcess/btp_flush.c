/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"

void btp_flush(struct btp_conn *c) __asm__("FUN_08214ae8");

void btp_flush(struct btp_conn *c)
{
    while (c->rxq.next != &c->rxq)
        dl_insertTail(&btpool_bufFree, dl_removeHead(&c->rxq));
}
