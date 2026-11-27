/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void *bt_setConnCb(void *p) __asm__("FUN_081f080c");

void *bt_setConnCb(void *p)
{
    void *old = bt_glob.f174;

    bt_glob.f174 = p;
    return old;
}
