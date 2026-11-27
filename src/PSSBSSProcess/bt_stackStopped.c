/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"

void bt_stackStopped(void) __asm__("FUN_081ea76c");

void bt_stackStopped(void)
{
    struct bt_coreEv e;

    if (bt_coreState != 1) {
        bt_coreState = 0;
        e.status = 0;
        bt_coreNotify(7, &e);
    } else
        bt_coreState = 0;
}
