/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

int bt_os_getTime(void) __asm__("FUN_081d5bd0");

int bt_os_getTime(void)
{
    return StarRec_PAL_getCurrentTime();
}
