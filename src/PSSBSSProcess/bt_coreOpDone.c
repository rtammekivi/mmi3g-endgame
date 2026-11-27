/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"

void bt_coreOpDone(unsigned short op) __asm__("FUN_081ea7a8");

void bt_coreOpDone(unsigned short op)
{
    if (bt_coreTimer.f28 != 0)
        bt_coreTimer.f28(op);
}
