/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"
#include "byteorder.h"

struct bt_runPkt {
    char pad0[0xc];
    unsigned short len;
    unsigned char flags;
    char padf[0x18 - 0xf];
    unsigned short f18;
    char pad1a[4];
    unsigned char f1e;
    unsigned char f1f;
    unsigned char buf[1];
};

struct bt_runConn {
    unsigned short handle;
    unsigned char flags;
    char pad3;
    struct dl q;
    struct bt_runPkt *cur;
    unsigned short left;
    char pad12[2];
    unsigned char *pos;
    char pad18[4];
};

struct bt_runMsg {
    struct dl dl;
    unsigned char op[3];
    char padb;
    unsigned char f0c;
    char pad0d[3];
    unsigned char *data;
    unsigned short len;
    char pad16[0x28 - 0x16];
    unsigned char f28;
};

struct bt_runCmd {
    struct dl dl;
    unsigned char op[2];
    unsigned char len;
    unsigned char data[1];
};

struct bt_runRx {
    struct dl dl;
    unsigned short len;
    char pada[2];
    unsigned char *data;
    unsigned char flags;
};

struct bt_runReg {
    struct dl dl;
    int (*tx)(struct bt_runMsg *m);
    char padc[4];
    int (*rx)(struct bt_runRx *p);
    int (*done)(struct bt_runRx *p);
};

struct bt_runEv {
    int status;
    unsigned short h;
    unsigned char *p;
};

struct bt_runGlob {
    char pad0[0x22fc];
    unsigned char up;
    char pad22fd[0x2300 - 0x22fd];
    struct bt_runConn conn[10];
    unsigned short nconn;
    unsigned short txIdx;
    unsigned char state;
    unsigned char txFlags;
    unsigned char connPend;
    unsigned char pending;
    unsigned short cfgA;
    unsigned short cfgB;
    char pad2424[0x245c - 0x2424];
    void (*send)(struct bt_runMsg *m);
    void (*freed)(unsigned char id);
    void (*f2464)(unsigned short op);
    void (*evCb)(int ev, void *e);
};

extern struct bt_runGlob bt_runGlob __asm__("d_083d6d6c");
extern struct dl bt_coreListA __asm__("d_083d8ea4");
extern struct dl bt_coreTxQ __asm__("d_083d8eb4");
extern struct dl bt_coreListE __asm__("d_083d8ec4");
extern struct dl bt_corePool __asm__("d_083d8ecc");
extern struct dl bt_coreCmd __asm__("d_083d8f64");
extern struct dl bt_coreRegs __asm__("d_083d9190");

void bt_os_stopHw(void) __asm__("FUN_081d5c10");
void bt_os_resumeHw(void) __asm__("FUN_081d5c24");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_coreNotify(int ev, void *e) __asm__("FUN_081ed320");
int bt_stackRestart(void) __asm__("FUN_081e9c40");
void bt_stackFail(int status) __asm__("FUN_081ea700");
void bt_coreRxTask(void) __asm__("FUN_081eb12c");
void bt_hciEventIn(struct bt_runRx *p) __asm__("FUN_081ea838");
unsigned short bt_connFind(unsigned short h) __asm__("FUN_081eb864");
void bt_poolFree(struct bt_runRx *p) __asm__("FUN_0822788c");
int bt_coreTxFill(unsigned short h) __asm__("FUN_081eac48");

void bt_coreRun(void) __asm__("FUN_081eb2cc");

static inline void bt_coreRunRx(void)
{
    struct bt_runEv ev;
    struct dl rx;
    struct bt_runRx *p;
    struct bt_runReg *r;
    int ret;
    unsigned char hdr;
    unsigned short len;

    hdr = 0;
    len = 0;
    ret = 0;
    bt_os_resumeHw();
    bt_coreRxTask();
    bt_os_stopHw();
    dl_replace(&rx, &bt_coreListA);
    while (rx.next != &rx) {
        p = (struct bt_runRx *)dl_removeHead(&rx);
        bt_os_resumeHw();
        bt_coreRxTask();
        for (r = (struct bt_runReg *)bt_coreRegs.next; r != (struct bt_runReg *)&bt_coreRegs;
             r = (struct bt_runReg *)r->dl.next)
            if (r->rx != 0 && (ret = r->rx(p)) != 0)
                break;
        if (ret == 0) {
            if (p->flags & 2)
                bt_hciEventIn(p);
            else {
                if (p->flags & 4) {
                    hdr = 4;
                    len = le16_get(p->data + 2);
                } else if (p->flags & 8) {
                    hdr = 3;
                    len = p->data[2];
                }
                if (len != 0) {
                    p->len -= hdr;
                    ev.status = 0;
                    ev.h = le16_get(p->data);
                    p->data += hdr;
                    ev.p = (unsigned char *)p;
                    if (bt_connFind(ev.h) != 0xffff) {
                        if (bt_runGlob.evCb != 0)
                            bt_runGlob.evCb(2, &ev);
                        else
                            bt_coreNotify(2, &ev);
                    }
                    p->data -= hdr;
                }
            }
        }
        ret = 0;
        for (r = (struct bt_runReg *)bt_coreRegs.next; r != (struct bt_runReg *)&bt_coreRegs;
             r = (struct bt_runReg *)r->dl.next)
            if (r->done != 0 && (ret = r->done(p)) != 0)
                break;
        if (ret != 0)
            return;
        bt_os_stopHw();
        bt_poolFree(p);
        bt_runGlob.freed(p->flags);
    }
    bt_os_resumeHw();
}

static inline void bt_coreRunTx(void)
{
    struct bt_runEv ev;
    struct bt_runReg *r;
    struct bt_runCmd *q;
    struct bt_runMsg *m;
    int ret;
    unsigned char n;

    n = 0;
    ret = 0;
    while (bt_coreTxQ.next != &bt_coreTxQ) {
        if (((bt_runGlob.up != 0) & (n == 0)) == 0 || bt_runGlob.send == 0)
            break;
        q = (struct bt_runCmd *)dl_removeHead(&bt_coreTxQ);
        if (bt_corePool.next == &bt_corePool) {
            dl_insertHead(&bt_coreTxQ, &q->dl);
            break;
        }
        m = (struct bt_runMsg *)dl_removeHead(&bt_corePool);
        if (le16_get(q->op) == 0x405)
            bt_runGlob.connPend++;
        m->f28 = 1;
        bt_memcpy(m->op, q->op, 3);
        m->data = q->data;
        m->len = q->len;
        if (m->len != 0)
            m->f0c = 1;
        else
            m->f0c = 0;
        for (r = (struct bt_runReg *)bt_coreRegs.next; r != (struct bt_runReg *)&bt_coreRegs;
             r = (struct bt_runReg *)r->dl.next)
            if (r->tx != 0 && (ret = r->tx(m)) != 0)
                break;
        if (ret != 0) {
            if (&q->dl != &bt_coreCmd) {
                ev.status = 0;
                ev.p = (unsigned char *)q;
                if (bt_runGlob.evCb != 0)
                    bt_runGlob.evCb(4, &ev);
                else
                    bt_coreNotify(4, &ev);
            }
            dl_insertTail(&bt_corePool, &m->dl);
            break;
        }
        bt_runGlob.send(m);
        n++;
        bt_runGlob.up--;
        dl_insertTail(&bt_coreListE, &q->dl);
    }
}

static inline void bt_coreRunConn(void)
{
    struct bt_runEv ev;
    unsigned int i;

    bt_runGlob.txFlags &= ~1;
    for (i = 0; i < 10; i++) {
        if (bt_runGlob.state == 4) {
            if ((bt_runGlob.conn[bt_runGlob.txIdx].flags & 1) && (bt_runGlob.conn[bt_runGlob.txIdx].flags & 2)
                && bt_runGlob.send != 0) {
                if (bt_runGlob.conn[bt_runGlob.txIdx].left != 0) {
                    bt_runGlob.txFlags |= 1;
                    if (bt_coreTxFill(bt_runGlob.conn[bt_runGlob.txIdx].handle))
                        return;
                } else if (bt_runGlob.conn[bt_runGlob.txIdx].cur == 0) {
                    ev.status = 0;
                    if (bt_runGlob.conn[bt_runGlob.txIdx].handle & 0xc000) {
                        if (bt_runGlob.connPend != 0)
                            continue;
                        if (bt_runGlob.conn[bt_runGlob.txIdx].handle == bt_runGlob.cfgB)
                            ev.h = 0x4f01;
                        else
                            ev.h = 0x8f00;
                    } else
                        ev.h = bt_runGlob.conn[bt_runGlob.txIdx].handle;
                    if (bt_runGlob.evCb != 0)
                        bt_runGlob.evCb(5, &ev);
                    else
                        bt_coreNotify(5, &ev);
                    if (ev.p != 0) {
                        bt_runGlob.conn[bt_runGlob.txIdx].cur = (struct bt_runPkt *)ev.p;
                        ((struct bt_runPkt *)ev.p)->f1e = 0;
                        bt_runGlob.conn[bt_runGlob.txIdx].pos = bt_runGlob.conn[bt_runGlob.txIdx].cur->buf;
                        bt_runGlob.conn[bt_runGlob.txIdx].left = bt_runGlob.conn[bt_runGlob.txIdx].cur->len
                            + bt_runGlob.conn[bt_runGlob.txIdx].cur->f1f;
                        if (bt_runGlob.conn[bt_runGlob.txIdx].cur->flags & 4)
                            bt_runGlob.conn[bt_runGlob.txIdx].left += bt_runGlob.conn[bt_runGlob.txIdx].cur->f18;
                        dl_insertTail(&bt_runGlob.conn[bt_runGlob.txIdx].q, (struct dl *)ev.p);
                    }
                    if (ev.p != 0) {
                        bt_runGlob.txFlags |= 1;
                        if (bt_coreTxFill(bt_runGlob.conn[bt_runGlob.txIdx].handle))
                            return;
                    } else {
                        bt_runGlob.conn[bt_runGlob.txIdx].flags &= ~2;
                        if (bt_runGlob.conn[bt_runGlob.txIdx].handle & (bt_runGlob.txFlags << 12))
                            bt_runGlob.txFlags &= ~0xc;
                    }
                }
            }
        }
        if (++bt_runGlob.txIdx > 9)
            bt_runGlob.txIdx = 0;
    }
}

void bt_coreRun(void)
{
    struct bt_runEv err;

    if (bt_runGlob.state == 0 || bt_runGlob.state == 2)
        return;
    bt_os_stopHw();
    if (bt_runGlob.pending != 0) {
        bt_os_resumeHw();
        err.status = 1;
        if (bt_runGlob.state == 1) {
            if (bt_runGlob.evCb == 0)
                goto fail;
            bt_runGlob.evCb(6, &err);
        } else {
            if (bt_runGlob.evCb != 0)
                bt_runGlob.evCb(8, &err);
            else
                bt_coreNotify(8, &err);
            if (bt_stackRestart() == 1)
fail:
                bt_stackFail(1);
        }
        bt_runGlob.pending = 0;
        return;
    }
    bt_coreRunRx();
    bt_coreRunTx();
    bt_coreRunConn();
}
