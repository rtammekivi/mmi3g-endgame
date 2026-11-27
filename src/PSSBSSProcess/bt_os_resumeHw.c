/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

int bt_os_resumeHw(void) __asm__("FUN_081d5c24");

int bt_os_resumeHw(void)
{
    return StarRec_PAL_BT_ResumeHw();
}
