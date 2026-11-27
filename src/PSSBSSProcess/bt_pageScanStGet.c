/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

extern unsigned char bt_pageScanSt __asm__("d_083d8e6d");

unsigned char bt_pageScanStGet(void) __asm__("FUN_081f12b4");

unsigned char bt_pageScanStGet(void)
{
    return bt_pageScanSt;
}
