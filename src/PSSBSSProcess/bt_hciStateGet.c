/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

unsigned char bt_hciStateGet(void) __asm__("FUN_081f129c");

unsigned char bt_hciStateGet(void)
{
    return bt_glob.hciState;
}
