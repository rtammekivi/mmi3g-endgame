/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

extern unsigned short bt_lastErr __asm__("d_083d8e58");

int bt_errMap(void) __asm__("FUN_081f12f8");

int bt_errMap(void)
{
    unsigned short e = bt_lastErr;

    if (e == 0)
        return 0;
    switch (e) {
    case 0x402 ... 0x404: case 0x40b ... 0x40e:
    case 0x809: case 0x80c ... 0x80d:
    case 0xc01: case 0xc03: case 0xc05: case 0xc08 ... 0xc0b: case 0xc0d:
    case 0xc11 ... 0xc2f: case 0xc31: case 0xc33: case 0xc36 ... 0xc3e:
    case 0x1001: case 0x1003: case 0x1005: case 0x1007: case 0x1009:
    case 0x1401 ... 0x1403: case 0x1405:
    case 0x1801 ... 0x1803:
        return 14;
    case 0x401: return 1;
    case 0x405: case 0x407: case 0x409 ... 0x40a: return 3;
    case 0x406: return 5;
    case 0x40f: return 29;
    case 0x411: return 6;
    case 0x413: return 8;
    case 0x415: return 9;
    case 0x417: return 10;
    case 0x419: return 7;
    case 0x41b: return 11;
    case 0x41d: return 12;
    case 0x41f: return 28;
    case 0x801: case 0x803 ... 0x806: return 20;
    case 0x807: return 13;
    case 0x80b: return 18;
    }
    return 0xff00;
}
