/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciReg {
    struct dl dl;
    void (*cb)(void *ev);
};

void bt_lnkFlushRegs(struct bt_lnk *l) __asm__("FUN_081eebd4");

void bt_lnkFlushRegs(struct bt_lnk *l)
{
    struct dl *e;

    while (l->regs.next != &l->regs) {
        e = dl_removeHead(&l->regs);
        e->next = e->prev = 0;
        bt_glob.f34 = e;
        ((struct bt_hciReg *)e)->cb(&bt_glob.f30);
    }
}
