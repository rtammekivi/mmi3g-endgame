/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

int *bt_getState(void) __asm__("FUN_081d5ebc");

int *bt_getState(void)
{
    return &bt_state;
}
