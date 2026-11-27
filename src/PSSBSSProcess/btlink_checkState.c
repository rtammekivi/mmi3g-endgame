/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

int btlink_checkState(void) __asm__("FUN_081d54ec");

int btlink_checkState(void)
{
    int ret = 0;

    if (bt_state() == 11)
        ret = 5;
    return ret;
}
