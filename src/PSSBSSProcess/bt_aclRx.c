/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
struct bt_lnk *bt_lnkByHandle(unsigned short h) __asm__("FUN_081ee118");
int bt_lnkRxReset(struct bt_lnk *l) __asm__("FUN_082284c8");
struct bt_l2ch *bt_l2chValid(unsigned short cid) __asm__("FUN_08229570");
int bt_l2sigCheck(unsigned char *p, unsigned short len) __asm__("FUN_08229a60");
void bt_l2sigRsp(unsigned char *p, unsigned short len) __asm__("FUN_08228fcc");
void bt_l2sigReq(unsigned char *p, unsigned short len, struct bt_lnk *l) __asm__("FUN_08229150");
void bt_l2chDeliver(struct bt_l2ch *c, unsigned char ev, unsigned short n) __asm__("FUN_082297c8");

void bt_aclRx(struct bt_pbuf *buf, unsigned short handle) __asm__("FUN_082284e8");

static void bt_l2sig(unsigned char *p, unsigned short len, struct bt_lnk *l)
{
    unsigned short n;

    if (bt_l2sigCheck(p, len) == 0) {
        bt_lnkRxReset(l);
        return;
    }
    while (len != 0) {
        n = le16_get(p + 2);
        if (p[0] & 1)
            bt_l2sigRsp(p, n);
        else
            bt_l2sigReq(p, n, l);
        len = len - n - 4;
        p += n + 4;
    }
}

static void bt_l2chRx(struct bt_l2ch *c, unsigned char *p, unsigned short len)
{
    if (c->reg->mtu < len) {
        bt_lnkRxReset(c->lnk);
        return;
    }
    ((unsigned char *)c)[0x30] = 0;
    bt_glob.ev.pkt = (struct bt_l2pkt *)p;
    *(unsigned short *)&bt_glob.ev.fc = len;
    bt_glob.ev.reg = c->reg;
    bt_l2chDeliver(c, 5, 0);
}

void bt_aclRx(struct bt_pbuf *buf, unsigned short handle)
{
    struct bt_pbuf b;
    struct bt_l2ch *c;
    struct bt_lnk *l;
    unsigned short len;
    unsigned short cid;
    unsigned short n;
    int lim;
    int t;

    memcpy(&b, buf, sizeof b);
    c = 0;
    l = bt_lnkByHandle(handle & 0xfff);
    if (l->f95 == 5)
        return;
    if ((handle >> 13) & 1) {
        if ((unsigned char)(l->f95 - 1) <= 1 && bt_lnkRxReset(l) != 0)
            return;
        l->f96 = 0;
        l->f95 = 1;
    }
    if ((unsigned char)(l->f95 - 1) > 1)
        return;
    if (l->f96 < 8 && l->f95 == 1) {
        lim = 8 - l->f96;
        t = b.len;
        if (t > lim)
            t = lim;
        n = t;
        bt_memcpy((unsigned char *)l->tbl + l->f96, b.data, n);
        b.len -= n;
        b.data += n;
        l->f96 += n;
        if (l->f96 < 4)
            return;
    }
    len = le16_get(l->tbl);
    cid = le16_get((unsigned char *)l->tbl + 2);
    if ((unsigned short)(cid - 0x40) <= 0x2a) {
        c = bt_l2chValid(cid);
        if (c == 0 || (unsigned char)(c->st - 4) > 1)
            goto bad;
    }
    if (l->f96 + b.len > 0x2a6) {
        bt_lnkRxReset(l);
        return;
    }
    if (cid == 2 && (bt_glob.sigFlags & 1) == 0) {
bad:
        l->f95 = 3;
        return;
    }
    bt_memcpy((unsigned char *)l->tbl + l->f96, b.data, b.len);
    l->f96 += b.len;
    if (len + 4 == l->f96) {
        l->f95 = 0;
        bt_glob.ev.lnk = l;
        bt_glob.ev.code = 5;
        bt_glob.ev.n = 0;
        if (c != 0) {
            bt_l2chRx(c, (unsigned char *)l->tbl + 4, len);
        } else if (cid == 1)
            bt_l2sig((unsigned char *)l->tbl + 4, len, l);
    } else if (len + 4 < l->f96)
        bt_lnkRxReset(l);
}
