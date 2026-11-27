/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_l2sigSent(struct bt_l2ch *c) __asm__("FUN_08229c08");
int bt_l2txQueue(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short n) __asm__("FUN_08227a80");
int bt_l2confReq(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short flags) __asm__("FUN_0822809c");
int bt_l2confRsp(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short result, unsigned short flags) __asm__("FUN_08228150");

int bt_l2confReq(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short flags)
{
    int r;

    c->flags |= 0x40;
    c->id = bt_glob.sigId == 0 ? (bt_glob.sigId = 2, 1) : bt_glob.sigId++;
    p->sig[0] = 4;
    p->sig[1] = c->id;
    p->sig[2] = p->len + 4;
    p->sig[3] = (p->len + 4) >> 8;
    p->sig[4] = c->rcid;
    p->sig[5] = c->rcid >> 8;
    p->sig[6] = flags;
    p->sig[7] = flags >> 8;
    p->extra = 8;
    r = bt_l2txQueue(c, p, 1);
    if (r == 2)
        bt_l2sigSent(c);
    return r;
}

int bt_l2confRsp(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short result, unsigned short flags)
{
    if (c->flags & 0x80)
        result |= 1;
    else if (result == 0)
        c->flags |= 0x20;
    p->rsp[0] = 5;
    p->rsp[1] = c->rid;
    p->sig[0] = p->len + 6;
    p->sig[1] = (p->len + 6) >> 8;
    p->sig[2] = c->rcid;
    p->sig[3] = c->rcid >> 8;
    p->sig[4] = flags;
    p->sig[5] = flags >> 8;
    p->sig[6] = result;
    p->sig[7] = result >> 8;
    p->extra = 10;
    return bt_l2txQueue(c, p, 1);
}

void *bt_lnkByHandle(unsigned short h) __asm__("FUN_081ee118");
void bt_l2chEvent(struct bt_l2ch *c, int ev) __asm__("FUN_08228bd8");
void bt_l2chDeliver(struct bt_l2ch *c, int ev, unsigned short n) __asm__("FUN_082297c8");
void bt_l2txDone(struct bt_l2pkt *p, int n, unsigned short handle) __asm__("FUN_082281e4");

void bt_l2txDone(struct bt_l2pkt *p, int n, unsigned short handle)
{
    unsigned short cid = p->cid;
    void *l;
    struct bt_l2ch *c;
    struct dl *q;
    unsigned int i;

    l = bt_lnkByHandle(handle & 0xfff);
    if ((unsigned short)(cid - 0x40) < 0x2b) {
        c = &bt_glob.l2ch[cid - 0x40];
        if (!(p->flags & 8) && c->st != 0)
            c->cnt--;
        bt_glob.ev.reg = c->reg;
        bt_glob.ev.lnk = l;
        if (p->flags & 2) {
            p->flags &= ~1;
            dl_insertTail(&bt_glob.sigq, &p->dl);
            if (n == 0 && c->st != 0)
                bt_l2chEvent(c, 18);
        } else {
            bt_glob.ev.pkt = p;
            bt_l2chDeliver(c, 6, n);
            return;
        }
    } else if (cid == 1) {
        p->flags &= ~1;
        dl_insertTail(&bt_glob.sigq, &p->dl);
    }
    if (bt_glob.sigFlags & 2) {
        bt_glob.sigFlags &= ~2;
        for (i = 0; i < 0x2b; i++) {
            if (bt_glob.l2ch[i].st > 1 && (bt_glob.l2ch[i].flags & 0x3000)) {
                q = &bt_glob.sigq;
                if (q->next == q) {
                    bt_glob.sigFlags |= 2;
                    return;
                }
                bt_l2chEvent(&bt_glob.l2ch[i], 23);
                if (bt_glob.l2ch[i].flags & 0x3000)
                    bt_glob.sigFlags |= 2;
            }
        }
    }
}
