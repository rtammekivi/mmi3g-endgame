/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void *bt_setF170(void *p) __asm__("FUN_081f08bc");

void *bt_setF170(void *p)
{
    void *old = bt_glob.f170;

    bt_glob.f170 = p;
    return old;
}
