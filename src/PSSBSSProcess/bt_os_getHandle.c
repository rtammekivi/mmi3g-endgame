/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

void *bt_os_getHandle(void) __asm__("FUN_081d5b58");

void *bt_os_getHandle(void)
{
    if (bt_handle == 0 && StarRec_PAL_BT_Init() >= 0)
        bt_handle = bt_stackOpen();
    return bt_handle;
}
