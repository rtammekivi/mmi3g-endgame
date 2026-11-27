/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"

int bt_coreSetCbs(int *cbs) __asm__("FUN_081ea6b0");

int bt_coreSetCbs(int *cbs)
{
    if (cbs != 0) {
        if (cbs[0] == 0)
            return 18;
        bt_coreTimer.f20 = cbs[0];
        bt_coreTimer.f24 = (void (*)(unsigned char))cbs[1];
        bt_coreTimer.f28 = (void (*)(unsigned short))cbs[2];
    } else {
        bt_coreTimer.f20 = (int)cbs;
        bt_coreTimer.f24 = (void (*)(unsigned char))cbs;
        bt_coreTimer.f28 = (void (*)(unsigned short))cbs;
    }
    return 0;
}
