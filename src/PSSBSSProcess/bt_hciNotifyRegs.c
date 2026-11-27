/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciReg {
    struct dl dl;
    void (*cb)(void *ev);
    unsigned short mask;
};

void bt_hciLock(void) __asm__("FUN_081efbcc");
void bt_hciKick(void) __asm__("FUN_081ebc34");

void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");

void bt_hciNotifyRegs(unsigned short mask)
{
    struct dl *e;
    struct dl *n;

    bt_hciLock();
    for (e = bt_glob.hq[0].next, n = e->next; e != &bt_glob.hq[0]; e = n, n = e->next)
        if (((struct bt_hciReg *)e)->mask & mask) {
            bt_glob.f34 = e;
            ((struct bt_hciReg *)e)->cb(&bt_glob.f30);
        }
    bt_hciKick();
}
