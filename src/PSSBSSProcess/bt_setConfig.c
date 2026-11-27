/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

void bt_setConfig(void *cfg) __asm__("FUN_081d764c");

void bt_setConfig(void *cfg)
{
    bt_config = cfg;
}
