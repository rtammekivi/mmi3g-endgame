/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btcore.h"
#include "byteorder.h"

struct bt_coreRx {
    struct dl dl;
    unsigned char h[2];
    char pada[0x28 - 0xa];
    unsigned char flags;
};

struct bt_coreRxReg {
    struct dl dl;
    void *f8;
    int (*rx)(struct bt_coreRx *m);
};

struct bt_coreTxPkt {
    struct dl dl;
    char pad8[0x1e - 8];
    unsigned char cnt;
};

struct bt_coreDone {
    int status;
    unsigned short h;
    void *p;
};

extern struct {
    struct dl rx;
    struct dl txq;
    struct dl pend;
    struct dl ev;
    struct dl done;
} bt_coreQ __asm__("d_083d8eac");
extern struct dl bt_coreListE __asm__("d_083d8ec4");
extern unsigned short bt_coreRxCnt __asm__("d_083d8f58");

unsigned short bt_connFind(unsigned short h) __asm__("FUN_081eb864");

void bt_coreRxTask(void) __asm__("FUN_081eb12c");

void bt_coreRxTask(void)
{
    int ret = 0;
    struct bt_coreRx *m;
    struct bt_coreRxReg *r;
    unsigned int i;
    struct bt_coreTxPkt *p;
    struct dl *q;
    struct dl *l;
    short h;
    struct bt_glob *g;
    struct bt_coreDone ev;
    register int r3 __asm__("r3");

    bt_os_stopHw();
    while (bt_coreListB.next != &bt_coreListB) {
        m = (struct bt_coreRx *)dl_removeHead(&bt_coreQ.rx);
        dl_insertTail(&bt_coreQ.done, &m->dl);
        bt_os_resumeHw();
        for (r = (struct bt_coreRxReg *)bt_coreRegs.next; r != (struct bt_coreRxReg *)&bt_coreRegs;
             r = (struct bt_coreRxReg *)r->dl.next)
            if (r->rx != 0 && (ret = r->rx(m)) != 0)
                break;
        if (m->flags & 0xc) {
            if (ret != 0)
                return;
            g = &bt_glob;
            bt_coreRxCnt++;
            i = bt_connFind(le16_get(m->h));
            if (i == 0xffff)
                return;
            l = &bt_glob.conn[i].q;
            if (l->next == l)
                goto next;
            p = (struct bt_coreTxPkt *)l->next;
            if (--p->cnt != 0)
                goto next;
            if ((int)p == g->conn[i].fc && g->conn[i].f10 != 0)
                goto next;
            p = (struct bt_coreTxPkt *)dl_removeHead(l);
            __asm__ ("" : "=r" (r3));
            __asm__ ("" : "+r" (p) : "r" (r3));
            h = bt_glob.conn[i].handle;
            if (bt_glob.cfgA == (unsigned short)h)
                h = 0x8f00;
            else {
                unsigned short b = bt_glob.cfgB;

                if ((unsigned short)h == b)
                    h = 0x4f01;
            }
            ev.h = h;
            ev.status = 0;
            ev.p = p;
            if (bt_coreTimer.f2c != 0)
                bt_coreTimer.f2c(3, &ev);
            else
                bt_coreNotify(3, (struct bt_coreEv *)&ev);
        } else if (bt_coreListE.next != &bt_coreListE) {
            q = dl_removeHead(&bt_coreListE);
            if (ret == 0 && q != &bt_coreCmd.dl) {
                ev.status = 0;
                ev.p = q;
                if (bt_coreTimer.f2c != 0)
                    bt_coreTimer.f2c(4, &ev);
                else
                    bt_coreNotify(4, (struct bt_coreEv *)&ev);
            }
        }
next:
        bt_os_stopHw();
    }
    bt_os_resumeHw();
}
