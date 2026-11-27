/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"

extern unsigned char bt_corePending __asm__("d_083d918b");

void bt_coreKickLater(void) __asm__("FUN_081eab98");

void bt_coreKickLater(void)
{
    bt_corePending = 1;
    bt_coreKick();
}
