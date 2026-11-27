/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

int bt_os_stopHw(void) __asm__("FUN_081d5c10");

int bt_os_stopHw(void)
{
    return StarRec_PAL_BT_StopHw();
}
