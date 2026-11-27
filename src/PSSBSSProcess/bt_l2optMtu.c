/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
void bt_l2txDone(struct bt_l2pkt *p, int n, unsigned short handle) __asm__("FUN_082281e4");
unsigned short bt_l2optMtu(unsigned char *opt, unsigned short len) __asm__("FUN_082298fc");
void bt_l2chFlushTx(struct bt_l2ch *c) __asm__("FUN_08229940");

unsigned short bt_l2optMtu(unsigned char *opt, unsigned short len)
{
    while (len) {
        if ((opt[0] & 0x7f) == 1)
            return le16_get(opt + 2);
        len = len - opt[1] - 2;
        opt += opt[1] + 2;
    }
    return 0;
}

void bt_l2chFlushTx(struct bt_l2ch *c)
{
    struct dl *n;
    struct dl *nx;

    for (n = c->lnk->q8c.next; n != &c->lnk->q8c; n = nx) {
        nx = n->next;
        if (((struct bt_l2pkt *)n)->cid == c->cid) {
            dl_unlink(n);
            bt_l2txDone((struct bt_l2pkt *)n, 17, c->lnk->handle);
        }
    }
}
