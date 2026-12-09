/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_secEv {
    unsigned char code;
    unsigned char f1[7];
    struct bt_sec *sec;
};

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
struct bt_l2pkt *bt_l2pktGet(int a) __asm__("FUN_08229894");
void bt_l2chEvent(struct bt_l2ch *c, int ev) __asm__("FUN_08228bd8");
int bt_l2confRsp(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short result, unsigned short flags) __asm__("FUN_08228150");
void bt_l2secCb(struct bt_secEv *e) __asm__("FUN_08228778");
void bt_l2confRspSend(struct bt_l2ch *c) __asm__("FUN_082287b4");

void bt_l2secCb(struct bt_secEv *e)
{
    struct bt_l2ch *c = (struct bt_l2ch *)((char *)e->sec - 0x38);

    c->flags &= ~1;
    if (e->code == 0x28)
        bt_l2chEvent(c, 19);
    else if (e->code == 0x29)
        bt_l2chEvent(c, 20);
}

void bt_l2confRspSend(struct bt_l2ch *c)
{
    struct bt_l2pkt *p;

    p = bt_l2pktGet(0);
    if (p == 0) {
        c->flags |= 0x2000;
        bt_glob.sigFlags |= 2;
        return;
    }
    c->flags &= ~0x2000;
    bt_memcpy(p->data, c->opt, c->optLen);
    p->len = c->optLen;
    if (bt_l2confRsp(c, p, c->result, c->flags >> 7 & 1) != 2)
        dl_insertTail(&bt_glob.sigq, &p->dl);
}

void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
int bt_l2confReq(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short flags) __asm__("FUN_0822809c");
void bt_l2confReqSend(struct bt_l2ch *c) __asm__("FUN_08228864");

void bt_l2confReqSend(struct bt_l2ch *c)
{
    struct bt_l2pkt *p;

    p = bt_l2pktGet(0);
    if (p == 0) {
        c->flags |= 0x1000;
        bt_glob.sigFlags |= 2;
        return;
    }
    c->flags &= ~0x1000;
    if (!(c->flags & 0x80) && c->reg->mtu != 0x2a0) {
        p->data[0] = 1;
        p->data[1] = 2;
        le16_put(p->data + 2, c->reg->mtu);
        p->len += 4;
    }
    if (bt_l2confReq(c, p, 0) != 2)
        dl_insertTail(&bt_glob.sigq, &p->dl);
}

unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
int bt_l2discReq(struct bt_l2ch *c) __asm__("FUN_08227e80");
void bt_l2chDeliver(struct bt_l2ch *c, unsigned char ev, unsigned short n) __asm__("FUN_082297c8");
unsigned short bt_l2optMtu(unsigned char *opt, unsigned short len) __asm__("FUN_082298fc");
void bt_l2sigSent(struct bt_l2ch *c) __asm__("FUN_08229c08");
void bt_l2timerStop(struct bt_l2ch *c) __asm__("FUN_08229c74");
void bt_l2chCfg(struct bt_l2ch *c, unsigned int ev) __asm__("FUN_0822891c");

static void bt_l2cfgReq(struct bt_l2ch *c)
{
    unsigned short mtu;
    unsigned char *p;
    unsigned char *o;
    int n;
    unsigned char ret;

    ret = 0;
    c->flags = (c->flags & ~0xa0) | 0x100;
    c->optLen = 0;
    if (le16_get(bt_glob.sigPkt + 6) & 1)
        c->flags |= 0x80;
    mtu = bt_l2optMtu(bt_glob.sigPkt + 8, bt_glob.sigLen - 4);
    if (mtu != 0)
        c->mtu = mtu;
    p = bt_glob.sigPkt + 8;
    n = bt_glob.sigLen - 4;
    o = c->opt;
    if (c->mtu < ((struct bt_l2Psm *)c->reg)->f8) {
        ret = 1;
        o[0] = 1;
        o[1] = 2;
        le16_put(c->opt + 2, ((struct bt_l2Psm *)c->reg)->f8);
        c->optLen += 4;
    }
    while (n != 0 && ret == 0) {
        switch (*p & 0x7f) {
        case 1:
            break;
        case 2:
            le16_get(p + 2);
            break;
        case 3:
            if (p[3] <= 1)
                break;
        default:
            if (!(*p & 0x80)) {
                o[0] = *p;
                o[1] = 0;
                ret = 3;
                c->optLen += 2;
            }
            break;
        }
        n -= p[1] + 2;
        p += p[1] + 2;
    }
    __asm__ volatile ("" : : "r" (p));
    c->result = ret;
    bt_l2confRspSend(c);
}

static void bt_l2cfgRsp(struct bt_l2ch *c)
{
    unsigned short a;
    unsigned short b;

    if (!(c->flags & 0x40)) {
        bt_glob.ev.n = 0;
        goto disc;
    }
    a = le16_get(bt_glob.sigPkt + 6);
    b = le16_get(bt_glob.sigPkt + 8);
    if (!(a & 1) && b == 0)
        c->flags |= 0x10;
    else
        c->flags &= ~0x40;
    if (!(a & 1)) {
        if (b != 0) {
            bt_glob.ev.n = b | 0x80;
disc:
            bt_l2discReq(c);
        }
    } else
        bt_l2confReqSend(c);
}

void bt_l2chCfg(struct bt_l2ch *c, unsigned int ev)
{
    unsigned short f;
    int t;

    switch (ev) {
    case 4:
        if ((c->flags & 0x14) == 0x14)
            bt_l2timerStop(c);
        bt_l2cfgReq(c);
        return;
    case 5:
        bt_l2cfgRsp(c);
    case 18:
        f = c->flags;
        t = f & 0x30;
        if (t == 0x30 && c->cnt == 0) {
            c->st = 5;
            if (f & 2)
                bt_l2chDeliver(c, 10, 0);
            else {
                c->flags |= 2;
                bt_l2chDeliver(c, 2, 0);
            }
        } else if (t == 0x10 && c->cnt == 0)
            bt_l2sigSent(c);
        return;
    case 23:
        if ((c->flags >> 13) & 1)
            bt_l2confRspSend(c);
        else
            bt_l2confReqSend(c);
        return;
    }
}
