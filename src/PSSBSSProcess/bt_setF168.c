/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void *bt_setF168(void *p) __asm__("FUN_081f08d4");

void *bt_setF168(void *p)
{
    void *old = bt_glob.f168;

    bt_glob.f168 = p;
    return old;
}
