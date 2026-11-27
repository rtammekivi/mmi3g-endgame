/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

int bt_setPageScan(int intv, int win) __asm__("FUN_081f123c");

int btmgr_setScanFlags(int *flags, int *discoverable) __asm__("FUN_08202c44");

int btmgr_setScanFlags(int *flags, int *discoverable)
{
    int ret = 5;
    int a = 0;
    int b = 0;

    if (btmgr.busy != 0)
        return 2;
    if (flags[0] == 1)
        a = 1;
    if (flags[1] == 1)
        a |= 2;
    if (flags[2] == 1)
        a |= 4;
    if (flags[3] == 1)
        a |= 8;
    if (flags[4] == 1)
        b = 1;
    if (flags[5] == 1)
        b |= 2;
    if (flags[6] == 1)
        b |= 4;
    if (flags[7] == 1)
        b |= 8;
    if (bt_setPageScan(a, b) == 0) {
        ret = 0;
        btmgr.connectable = a;
        btmgr.discoverable = b;
    }
    *discoverable = btmgr_isDiscoverable();
    return ret;
}
