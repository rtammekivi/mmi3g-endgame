/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

unsigned bt_devGetCount(void) __asm__("FUN_081e08b0");

unsigned bt_devGetCount(void)
{
    return bt_devCount;
}
