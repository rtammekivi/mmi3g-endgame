/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_secEv {
    unsigned char code;
    unsigned char f1[7];
    struct bt_sec *sec;
};

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
struct bt_l2pkt *bt_l2pktGet(int a) __asm__("FUN_08229894");
void bt_l2chEvent(struct bt_l2ch *c, unsigned int ev) __asm__("FUN_08228bd8");
int bt_l2confRsp(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short result, unsigned short flags) __asm__("FUN_08228150");
void bt_l2secCb(struct bt_secEv *e) __asm__("FUN_08228778");
void bt_l2confRspSend(struct bt_l2ch *c) __asm__("FUN_082287b4");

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

int bt_lnkReqStart(struct bt_sec *r) __asm__("FUN_081f0ae8");
int bt_lnkReqCancel(struct bt_sec *r) __asm__("FUN_081f0bd8");
int bt_l2connReq(struct bt_l2ch *c) __asm__("FUN_08227b04");
int bt_l2connRsp(struct bt_l2ch *c) __asm__("FUN_08227cb0");
int bt_l2discRsp(struct bt_l2ch *c) __asm__("FUN_08227ff8");
void bt_l2chFree(struct bt_l2ch *c) __asm__("FUN_08229814");
void bt_l2chClose(struct bt_l2ch *c, unsigned short reason) __asm__("FUN_082299a4");
void bt_l2cfgTimer(struct bt_l2ch *c) __asm__("FUN_08229c34");

static inline void bt_l2chConnWait(struct bt_l2ch *c, unsigned int ev)
{
    int r;
    int reason;

    if (ev == 3) {
        switch (le16_get(bt_glob.sigPkt + 8)) {
        case 0:
            c->st = 4;
            c->rcid = le16_get(bt_glob.sigPkt + 4);
            bt_l2confReqSend(c);
            return;
        case 1:
            c->rcid = le16_get(bt_glob.sigPkt + 4);
            bt_l2cfgTimer(c);
            return;
        default:
            *&reason = le16_get(bt_glob.sigPkt + 8) | 0x40;
            break;
        }
    } else if (ev == 23 || ev == 19 || ev == 11) {
        c->flags &= ~0x1000;
        r = bt_l2connReq(c);
        if (r == 2)
            return;
        reason = r == 23 ? 0x81 : 0;
    } else if (ev == 20)
        reason = 5;
    else
        return;
    bt_l2chClose(c, reason);
}

void bt_l2chEvent(struct bt_l2ch *c, unsigned int ev)
{
    int r;
    unsigned short why;

    if (c->cid == 0)
        return;
    {
        struct bt_lnk *l = c->lnk;

        bt_glob.ev.lnk = l;
    }
    bt_glob.ev.reg = c->reg;
    switch (ev) {
    case 16:
    case 17:
        if ((unsigned char)(c->st - 8) <= 1) {
            c->st = 0;
            bt_l2chDeliver(c, 7, 16);
            bt_l2chFree(c);
        } else {
            if (c->flags & 1) {
                c->flags &= ~1;
                bt_lnkReqCancel(&c->sec);
            }
            why = 2;
            goto close;
        }
        break;
    case 21:
        why = 3;
        goto close;
    case 1:
        why = 0;
        goto close;
    case 6:
        if (c->flags & 1) {
            c->flags &= ~1;
            bt_lnkReqCancel(&c->sec);
        }
        if (c->st == 6)
            c->st = 7;
        else if (c->st != 7) {
            c->st = 7;
            bt_l2chDeliver(c, 3, 0);
        }
        bt_l2discRsp(c);
        break;
    case 22:
        if (c->st == 5)
            bt_l2chDeliver(c, 8, 0);
        break;
    default:
        switch (c->st) {
        case 0:
        case 1:
            if (ev == 2) {
                c->st = 3;
                c->sec.f14 = 1;
                c->sec.addr = c->lnk;
                c->sec.psm = c->reg->psm;
                c->sec.cb = (void *)bt_l2secCb;
                r = bt_lnkReqStart(&c->sec);
                if (r == 2) {
                    c->flags |= 0x401;
                    c->result = 1;
                    bt_l2cfgTimer(c);
                    bt_l2connRsp(c);
                } else if (r == 1) {
                    c->flags |= 0x400;
                    c->result = 3;
                    bt_l2connRsp(c);
                } else
                    bt_l2chDeliver(c, 1, 0);
            } else if (ev == 18) {
                if (c->st == 1 && c->cnt == 0)
                    bt_l2chClose(c, c->result);
            }
            break;
        case 2:
            bt_l2chConnWait(c, ev);
            break;
        case 3:
            if (ev == 18) {
                if (c->result == 0) {
                    c->st = 4;
                    bt_l2confReqSend(c);
                } else if (c->result != 1)
                    bt_l2chClose(c, 1);
            } else if (ev == 19) {
                c->flags &= ~0x401;
                bt_l2timerStop(c);
                bt_l2chDeliver(c, 1, 0);
            } else if (ev == 20) {
                c->flags &= ~1;
                c->result = 3;
                bt_l2timerStop(c);
                bt_l2connRsp(c);
            } else if (ev == 23 || ev == 11) {
                c->flags &= ~0x2000;
                bt_l2connRsp(c);
            }
            break;
        case 4:
            bt_l2chCfg(c, ev);
            break;
        case 5:
            if (ev == 4) {
                c->st = 4;
                c->flags &= ~0x70;
                bt_l2chDeliver(c, 9, 0);
                bt_l2confReqSend(c);
                bt_l2chCfg(c, 4);
            }
            break;
        case 6:
            if (ev == 23)
                bt_l2discReq(c);
            else if (ev == 7) {
                if (bt_glob.ev.n == 0)
                    bt_l2chClose(c, 1);
                else
                    bt_l2chClose(c, bt_glob.ev.n);
            }
            break;
        case 7:
            if (ev == 18) {
                if (c->cnt == 0 && ((c->flags >> 13) ^ 1) & 1)
                    bt_l2chClose(c, 1);
            } else if (ev == 23)
                bt_l2discRsp(c);
            break;
        case 8:
        case 9:
            if (ev != 18)
                bt_l2chFree(c);
            break;
        }
    }
    return;
close:
    bt_l2chClose(c, why);
}
