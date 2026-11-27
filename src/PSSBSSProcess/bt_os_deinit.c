/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

void bt_os_deinit(void) __asm__("FUN_081d5b94");

void bt_os_deinit(void)
{
    if (bt_handle != 0) {
        bt_stackClose();
        bt_handle = 0;
        StarRec_PAL_BT_Deinit();
    }
}
