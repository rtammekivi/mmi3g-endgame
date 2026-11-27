/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciReg {
    struct dl dl;
    void (*cb)(void *ev);
};

void bt_hciLock(void) __asm__("FUN_081efbcc");
void bt_hciKick(void) __asm__("FUN_081ebc34");

void bt_hciNotifyAll(void) __asm__("FUN_081ec30c");

void bt_hciNotifyAll(void)
{
    struct dl *e;
    struct dl *n;

    bt_hciLock();
    for (e = bt_glob.hq[0].next, n = e->next; e != &bt_glob.hq[0]; e = n, n = e->next) {
        bt_glob.f34 = e;
        ((struct bt_hciReg *)e)->cb(&bt_glob.f30);
    }
    bt_hciKick();
}
