/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"

void bt_coreRegsInit(void) __asm__("FUN_081ebafc");

void bt_coreRegsInit(void)
{
    bt_coreRegs.prev = &bt_coreRegs;
    bt_coreRegs.next = &bt_coreRegs;
}
