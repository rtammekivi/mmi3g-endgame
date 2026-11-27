/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"

void bt_setEventCb(void (*cb)(unsigned char ev, void *arg)) __asm__("FUN_081ea6e8");

void bt_setEventCb(void (*cb)(unsigned char ev, void *arg))
{
    bt_coreTimer.f2c = cb;
}
