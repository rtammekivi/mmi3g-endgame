/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_secOp {
    struct dl dl;
    void (*cb)(void *ev);
    char padc[0xc];
    unsigned char st;
    char pad19[0xb];
    char tmr[0x10];
};

unsigned int bt_secStep(struct bt_secOp *op) __asm__("FUN_081f307c");
void dl_unlink(struct dl *n) __asm__("FUN_081ea160");
void bt_timerStop(void *t, int lock) __asm__("FUN_081e9984");
void bt_hciKick(void) __asm__("FUN_081ebc34");

static inline void bt_secDone(struct dl *e, unsigned char ev)
{
    dl_unlink(e);
    bt_timerStop(((struct bt_secOp *)e)->tmr, 1);
    bt_glob.f30 = ev;
    bt_glob.req = e;
    if (((struct bt_secOp *)e)->st == 0)
        ((struct bt_secOp *)e)->st = ev;
    else
        ((struct bt_secOp *)e)->cb(&bt_glob.f30);
}

void bt_lnkSecRun(struct bt_lnk *l) __asm__("FUN_081f321c");

void bt_lnkSecRun(struct bt_lnk *l)
{
    struct dl *e;
    struct dl *n;

    for (e = l->q5c.next, n = e->next; e != &l->q5c; e = n, n = e->next) {
        switch (bt_secStep((struct bt_secOp *)e)) {
        case 0:
            bt_secDone(e, 40);
            break;
        case 1:
            bt_secDone(e, 41);
            break;
        case 2:
            bt_hciKick();
            break;
        }
    }
    if (l->q5c.next == &l->q5c)
        l->f78 = 0;
}
