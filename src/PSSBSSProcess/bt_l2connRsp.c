/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_l2pkt *bt_l2pktGet(int a) __asm__("FUN_08229894");
int bt_l2txQueue(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short n) __asm__("FUN_08227a80");
int bt_l2connRsp(struct bt_l2ch *c) __asm__("FUN_08227cb0");
struct bt_l2ch *bt_l2chValid(unsigned short cid) __asm__("FUN_08229570");
int bt_l2connAccept(unsigned short cid, unsigned short res) __asm__("FUN_08227d8c");
int bt_l2send(unsigned short cid, struct bt_l2pkt *p) __asm__("FUN_08227e14");

int bt_l2connRsp(struct bt_l2ch *c)
{
    struct bt_l2pkt *p;
    int r;

    p = bt_l2pktGet(0);
    if (p == 0) {
        c->flags |= 0x2000;
        bt_glob.sigFlags |= 2;
        return 2;
    }
    p->sig[0] = 3;
    p->sig[1] = c->rid;
    p->sig[2] = 8;
    p->sig[3] = 0;
    p->sig[4] = c->cid;
    p->sig[5] = c->cid >> 8;
    p->sig[6] = c->rcid;
    p->sig[7] = c->rcid >> 8;
    p->extra = 8;
    p->data[0] = c->result;
    p->data[1] = c->result >> 8;
    p->data[2] = 0;
    p->data[3] = 0;
    p->len = 4;
    r = bt_l2txQueue(c, p, 1);
    if (r != 2)
        dl_insertTail(&bt_glob.sigq, &p->dl);
    return r;
}

int bt_l2connAccept(unsigned short cid, unsigned short res)
{
    struct bt_l2ch *c;

    c = bt_l2chValid(cid);
    if (c == 0 || (c->st != 3 | res > 4))
        return 1;
    if ((c->flags & 0x200) && (c->result != 1 | res == 1))
        return 19;
    c->result = res;
    c->flags |= 0x200;
    return bt_l2connRsp(c);
}

int bt_l2send(unsigned short cid, struct bt_l2pkt *p)
{
    struct bt_l2ch *c;

    if (bt_l2chValid(cid) == 0)
        return 1;
    if (p->flags & 0xfa)
        return 1;
    c = &bt_glob.l2ch[cid - 0x40];
    if (c->st != 5)
        return 1;
    return bt_l2txQueue(c, p, c->rcid);
}
