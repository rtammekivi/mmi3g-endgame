/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

unsigned char bt_setF178(unsigned char v) __asm__("FUN_081f0824");

int btmgr_setScanMode(int mode, int *discoverable) __asm__("FUN_08202bf0");

int btmgr_setScanMode(int mode, int *discoverable)
{
    int old = btmgr.scanMode;

    btmgr.scanMode = mode;
    *discoverable = btmgr_isDiscoverable();
    switch (mode) {
    case 0:
        bt_setF178(0);
        break;
    case 1:
        bt_setF178(2);
        break;
    }
    return old;
}
