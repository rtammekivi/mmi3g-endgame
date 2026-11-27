/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

extern unsigned short bt_pageScanIntv __asm__("d_083d8e5a");
extern unsigned short bt_pageScanWin __asm__("d_083d8e5c");
extern unsigned char bt_pageScanSt __asm__("d_083d8e6d");

void bt_hciCmd2(void) __asm__("FUN_081ebf38");

int bt_setPageScan(unsigned short intv, unsigned short win) __asm__("FUN_081f123c");

int bt_setPageScan(unsigned short intv, unsigned short win)
{
    unsigned short old;

    if ((intv & 0xfff0) || (win & 0xfff0))
        return 1;
    old = bt_pageScanIntv;
    bt_pageScanIntv = intv;
    bt_pageScanWin = win;
    if ((bt_pageScanSt > 1) & (old != intv))
        bt_hciCmd2();
    return 0;
}
