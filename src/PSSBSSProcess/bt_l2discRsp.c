/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_l2pkt *bt_l2pktGet(int a) __asm__("FUN_08229894");
int bt_l2txQueue(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short n) __asm__("FUN_08227a80");
int bt_l2discRsp(struct bt_l2ch *c) __asm__("FUN_08227ff8");

int bt_l2discRsp(struct bt_l2ch *c)
{
    struct bt_l2pkt *p;

    c->flags &= 0xcfff;
    p = bt_l2pktGet(0);
    if (p == 0) {
        c->flags |= 0x2000;
        bt_glob.sigFlags |= 2;
        return 2;
    }
    p->sig[0] = 7;
    p->sig[1] = c->rid;
    p->sig[2] = 4;
    p->sig[3] = 0;
    p->sig[4] = c->cid;
    p->sig[5] = c->cid >> 8;
    p->sig[6] = c->rcid;
    p->sig[7] = c->rcid >> 8;
    p->extra = 8;
    return bt_l2txQueue(c, p, 1);
}
