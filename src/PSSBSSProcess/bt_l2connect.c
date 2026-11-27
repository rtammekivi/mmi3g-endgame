/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_l2pkt *bt_l2pktGet(int a) __asm__("FUN_08229894");
void bt_l2sigSent(struct bt_l2ch *c) __asm__("FUN_08229c08");
int bt_l2txQueue(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short n) __asm__("FUN_08227a80");
int bt_l2connReq(struct bt_l2ch *c) __asm__("FUN_08227b04");
int bt_l2regCheck(struct bt_l2reg *r) __asm__("FUN_082295b4");
struct bt_l2ch *bt_l2chAlloc(struct bt_l2reg *r, void *addr, int *rc) __asm__("FUN_08229774");
void bt_l2chFree(struct bt_l2ch *c) __asm__("FUN_08229814");
int bt_secAdd(struct bt_sec *s) __asm__("FUN_081f0ae8");
void bt_l2secCb(void *ev) __asm__("FUN_08228778");
int bt_l2connect(struct bt_l2reg *reg, unsigned short psm, void *addr, int a4, unsigned short *cid) __asm__("FUN_08227bec");

int bt_l2connReq(struct bt_l2ch *c)
{
    struct bt_l2pkt *p;
    int r;

    p = bt_l2pktGet(0);
    if (p == 0) {
        c->flags |= 0x1000;
        bt_glob.sigFlags |= 2;
        return 2;
    }
    c->id = bt_glob.sigId == 0 ? (bt_glob.sigId = 2, 1) : bt_glob.sigId++;
    p->sig[0] = 2;
    p->sig[1] = c->id;
    p->sig[2] = 4;
    p->sig[3] = 0;
    p->sig[4] = c->psm;
    p->sig[5] = c->psm >> 8;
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

int bt_l2connect(struct bt_l2reg *reg, unsigned short psm, void *addr, int a4, unsigned short *cid)
{
    struct bt_l2ch *c;
    int rc;

    if (!bt_l2regCheck(reg))
        return 18;
    c = bt_l2chAlloc(reg, addr, &rc);
    if (c) {
        c->st = 2;
        c->psm = psm;
        c->sec.addr = addr;
        c->sec.psm = reg->psm;
        c->sec.f14 = 0;
        c->sec.cb = bt_l2secCb;
        rc = bt_secAdd(&c->sec);
        if (rc == 2)
            c->flags |= 1;
        else if (rc != 0)
            rc = 20;
        if (rc == 0)
            rc = bt_l2connReq(c);
        if (rc == 2)
            *cid = c->cid;
        else
            bt_l2chFree(c);
    }
    return rc;
}
