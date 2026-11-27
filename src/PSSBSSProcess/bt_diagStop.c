/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

int bt_shutdown(void) __asm__("FUN_081d7830");

int bt_diagStop(void) __asm__("FUN_081d78ac");

int bt_diagStop(void)
{
    StarRec_PAL_BT_Set_Diag_init(0);
    if (bt_handlers.pad[0] > 1)
        bt_shutdown();
    return 0;
}
