/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"

int bt_stackReady(void) __asm__("FUN_081ea560");

int bt_stackReady(void)
{
    bt_coreUp = 1;
    bt_coreQueue(0x1005, 0, &bt_coreCmd, 1);
    return 2;
}
