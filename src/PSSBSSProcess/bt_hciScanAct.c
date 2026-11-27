/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

extern unsigned short bt_inqScanIval __asm__("d_083d8d8e");
extern unsigned short bt_inqScanWin __asm__("d_083d8d90");
extern unsigned short bt_pageScanIval __asm__("d_083d8d92");
extern unsigned short bt_pageScanWin __asm__("d_083d8d94");

int bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");

int bt_hciScanAct(unsigned short op, unsigned short *p) __asm__("FUN_081ed658");

int bt_hciScanAct(unsigned short op, unsigned short *p)
{
    unsigned short win, ival, w, i;
    unsigned short di, dw;

    if (op == 0xc1c) {
        win = bt_pageScanWin;
        ival = bt_pageScanIval;
        w = p[3];
        p += 2;
        dw = 0;
        di = 0;
    } else {
        win = bt_inqScanWin;
        ival = bt_inqScanIval;
        w = p[1];
        dw = 0;
        di = 0;
    }
    i = *p;
    if (i != ival || w != win) {
        if (i == 0)
            i = di;
        if (w == 0)
            w = dw;
        le16_put(&bt_glob.f63, i);
        le16_put(&bt_glob.f63 + 2, w);
        bt_hciSend(op, 4);
        return 1;
    }
    return 0;
}
