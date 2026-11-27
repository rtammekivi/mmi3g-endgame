/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_l2pkt *bt_l2pktGet(int a) __asm__("FUN_08229894");
void bt_l2sigSent(struct bt_l2ch *c) __asm__("FUN_08229c08");
void bt_l2timerStop(struct bt_l2ch *c) __asm__("FUN_08229c74");
int bt_l2txQueue(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short n) __asm__("FUN_08227a80");
int bt_l2discReq(struct bt_l2ch *c) __asm__("FUN_08227e80");

int bt_l2discReq(struct bt_l2ch *c)
{
    struct bt_l2pkt *p;
    int r;

    if (c->flags & 0xc)
        bt_l2timerStop(c);
    c->st = 6;
    c->id = bt_glob.sigId == 0 ? (bt_glob.sigId = 2, 1) : bt_glob.sigId++;
    c->flags &= 0xcfff;
    p = bt_l2pktGet(0);
    if (p == 0) {
        c->flags |= 0x1000;
        bt_glob.sigFlags |= 2;
        return 2;
    }
    p->sig[0] = 6;
    p->sig[1] = c->id;
    p->sig[2] = 4;
    p->sig[3] = 0;
    p->sig[4] = c->rcid;
    p->sig[5] = c->rcid >> 8;
    p->sig[6] = c->cid;
    p->sig[7] = c->cid >> 8;
    p->extra = 8;
    r = bt_l2txQueue(c, p, 1);
    if (r == 2)
        bt_l2sigSent(c);
    else
        dl_insertTail(&bt_glob.sigq, &p->dl);
    return r;
}
