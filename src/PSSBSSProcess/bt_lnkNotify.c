/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciReg {
    struct dl dl;
    void (*cb)(void *ev);
};

void bt_lnkNotify(struct bt_lnk *l) __asm__("FUN_081ee174");

void bt_lnkNotify(struct bt_lnk *l)
{
    struct dl *e;
    struct dl *n;

    for (e = l->regs.next, n = e->next; e != &l->regs; e = n, n = e->next) {
        bt_glob.f34 = e;
        ((struct bt_hciReg *)e)->cb(&bt_glob.f30);
    }
}
