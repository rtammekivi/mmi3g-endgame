/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

void bt_timerTick(void) __asm__("FUN_081e9a60");

int bt_stackReset(void) __asm__("FUN_08202180");

int bt_stackReset(void)
{
    int i;

    bt_timerTick();
    for (i = 0; btmgr.modules[i].start != 0; i++) {
        if (btmgr.modules[i].reset != 0)
            btmgr.modules[i].reset();
    }
    return 0;
}
