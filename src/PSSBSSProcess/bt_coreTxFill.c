/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"
#include "byteorder.h"

struct bt_txPkt {
    struct dl dl;
    unsigned char *data;
    unsigned short len;
    unsigned char flags;
    char padf[0x14 - 0xf];
    unsigned char *tail;
    unsigned short tailLen;
    char pad1a[4];
    unsigned char nsent;
    unsigned char hdrLen;
    unsigned char buf[25];
    unsigned char hdrEnd[1];
};

struct bt_txConn {
    unsigned short handle;
    unsigned char flags;
    char pad3;
    struct dl q;
    struct bt_txPkt *cur;
    unsigned short left;
    unsigned short segLeft;
    unsigned char *pos;
    unsigned char seg;
    char pad19;
    unsigned short busy;
};

struct bt_txMsg {
    struct dl dl;
    unsigned char handle[2];
    unsigned char len[2];
    unsigned char nseg;
    char padd[3];
    struct {
        unsigned char *data;
        unsigned short len;
        char pad6[2];
    } seg[3];
    unsigned char flags;
};

struct bt_txReg {
    struct dl dl;
    int (*tx)(struct bt_txMsg *m);
};

struct bt_txEv {
    int status;
    unsigned short h;
    void *p;
};

struct bt_txGlob {
    char pad0[0x21ec];
    unsigned short aclFree;
    unsigned short aclMtu;
    unsigned short acl;
    unsigned char scoMtu;
    char pad21f3[0x2300 - 0x21f3];
    struct bt_txConn conn[10];
    char pad2418[0x2468 - 0x2418];
    void (*evCb)(int ev, void *e);
};

extern struct bt_txGlob bt_txGlob __asm__("d_083d6d6c");
extern struct {
    char pad0[32];
    void (*send)(struct bt_txMsg *m);
} bt_coreHooks __asm__("d_083d91a8");
extern unsigned short bt_coreBufs __asm__("d_083d8f58");
extern unsigned short bt_coreAclCnt __asm__("d_083d8f5c");
extern struct dl bt_corePool __asm__("d_083d8ecc");
extern struct dl bt_coreRegs __asm__("d_083d9190");

void bt_coreNotify(int ev, void *e) __asm__("FUN_081ed320");
unsigned short bt_connFind(unsigned short h) __asm__("FUN_081eb864");

int bt_coreTxFill(unsigned short h) __asm__("FUN_081eac48");

static inline int bt_txMin(int a, int b)
{
    if (a > b)
        a = b;
    return a;
}

static inline void bt_coreTxCount(int idx, unsigned short *n)
{
    struct bt_txEv ev;

    *n = 0;
    if (bt_txGlob.conn[idx].flags & 4) {
        *n = bt_txGlob.conn[idx].left / bt_txGlob.aclMtu;
        if (bt_txGlob.conn[idx].left % bt_txGlob.aclMtu)
            (*n)++;
    } else if (bt_txGlob.conn[idx].flags & 8) {
        if (bt_txGlob.scoMtu == 0) {
            struct dl *p = dl_removeHead(&bt_txGlob.conn[idx].q);

            bt_txGlob.conn[idx].left = 0;
            bt_txGlob.conn[idx].cur = 0;
            ev.p = p;
            ev.h = bt_txGlob.conn[idx].handle;
            ev.status = 23;
            if (bt_txGlob.evCb != 0)
                bt_txGlob.evCb(3, &ev);
            else
                bt_coreNotify(3, &ev);
            return;
        }
        *n = bt_txGlob.conn[idx].left / bt_txGlob.scoMtu;
        if (bt_txGlob.conn[idx].left % bt_txGlob.scoMtu)
            (*n)++;
    } else
        return;
    if (bt_txGlob.conn[idx].flags & 4)
        *n = *n < bt_txGlob.acl ? *n : bt_txGlob.acl;
    else if (!(bt_txGlob.conn[idx].flags & 8))
        return;
    *n = *n < bt_coreBufs ? *n : bt_coreBufs;
}

int bt_coreTxFill(unsigned short h)
{
    unsigned short n = 0;
    struct bt_txMsg *m;
    unsigned int i;
    unsigned char nseg;
    unsigned short sent = 0;
    int full;
    unsigned short len = 0;
    int ret = 0;
    int idx;
    struct bt_txReg *r;
    unsigned char *data;
    int done;

    idx = bt_connFind(h);
    bt_coreTxCount(idx, &n);
    full = bt_coreAclCnt == 0;
    for (i = 0; i < n; i++) {
        if (bt_corePool.next == &bt_corePool)
            break;
        m = (struct bt_txMsg *)dl_removeHead(&bt_corePool);
        if (bt_txGlob.conn[idx].flags & 4)
            m->flags = 4;
        else
            m->flags = 8;
        m->flags |= 16;
        nseg = 0;
        sent = 0;
        if (bt_txGlob.conn[idx].pos == bt_txGlob.conn[idx].cur->buf) {
            if (m->flags & 4)
                h = (h | 0x2000) & ~0x1000;
            bt_txGlob.conn[idx].seg = 0;
            data = bt_txGlob.conn[idx].cur->hdrEnd - bt_txGlob.conn[idx].cur->hdrLen;
            bt_txGlob.conn[idx].segLeft = bt_txGlob.conn[idx].cur->hdrLen;
        } else {
            if (m->flags & 4)
                h = (h | 0x1000) & ~0x2000;
            data = bt_txGlob.conn[idx].pos;
        }
        done = 0;
        do {
            switch (bt_txGlob.conn[idx].seg) {
            case 0:
                if (bt_txGlob.conn[idx].segLeft != 0)
                    break;
                bt_txGlob.conn[idx].seg = 1;
                if (bt_txGlob.conn[idx].cur->len != 0) {
                    data = bt_txGlob.conn[idx].cur->data;
                    bt_txGlob.conn[idx].segLeft = bt_txGlob.conn[idx].cur->len;
                }
            case 1:
                if (bt_txGlob.conn[idx].segLeft != 0)
                    break;
                bt_txGlob.conn[idx].seg = 2;
                if (bt_txGlob.conn[idx].cur->flags & 4) {
                    data = bt_txGlob.conn[idx].cur->tail;
                    bt_txGlob.conn[idx].segLeft = bt_txGlob.conn[idx].cur->tailLen;
                }
            case 2:
                if (bt_txGlob.conn[idx].segLeft == 0) {
                    m->flags &= ~16;
                    done = 1;
                }
                break;
            }
            if (!done) {
                if (m->flags & 4)
                    len = bt_txMin(bt_txGlob.conn[idx].segLeft, bt_txGlob.aclMtu - sent);
                else if (m->flags & 8)
                    len = bt_txMin(bt_txGlob.conn[idx].segLeft, bt_txGlob.scoMtu - sent);
                m->seg[nseg].len = len;
                m->seg[nseg].data = data;
                bt_txGlob.conn[idx].segLeft -= len;
                bt_txGlob.conn[idx].left -= len;
                bt_txGlob.conn[idx].pos = data + len;
                sent += len;
                nseg++;
                if (m->flags & 4) {
                    if (sent == bt_txGlob.aclMtu) {
                        m->flags &= ~16;
                        done = 1;
                    }
                } else {
                    if (sent == bt_txGlob.scoMtu) {
                        m->flags &= ~16;
                        done = 1;
                    }
                }
            }
        } while (!done);
        if (m->flags & 4)
            bt_coreAclCnt--;
        m->nseg = nseg;
        bt_txGlob.conn[idx].busy++;
        le16_put(m->handle, h);
        if (m->flags & 4)
            le16_put(m->len, sent);
        else {
            m->len[0] = sent;
            m->len[1] = 0;
        }
        bt_txGlob.conn[idx].cur->nsent++;
        bt_txGlob.aclFree--;
        for (r = (struct bt_txReg *)bt_coreRegs.next; r != (struct bt_txReg *)&bt_coreRegs;
             r = (struct bt_txReg *)r->dl.next)
            if (r->tx != 0 && (ret = r->tx(m)) != 0)
                break;
        if (ret == 0)
            bt_coreHooks.send(m);
        else
            dl_insertTail(&bt_corePool, &m->dl);
        if (bt_txGlob.conn[idx].left == 0)
            bt_txGlob.conn[idx].cur = 0;
    }
    return sent ? 0 : full;
}
