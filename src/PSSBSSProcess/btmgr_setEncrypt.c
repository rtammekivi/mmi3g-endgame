/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

int bt_regAuthOff(struct btmgr *r) __asm__("FUN_081f0cfc");
int bt_regAuthOn(struct btmgr *r, int mode) __asm__("FUN_081f0ca0");

int btmgr_setEncrypt(int mode, int on) __asm__("FUN_08202aa0");

int btmgr_setEncrypt(int mode, int on)
{
    int ret;
    int r;

    if (btmgr.busy != 0)
        return 2;
    if (on == 0)
        r = bt_regAuthOff(&btmgr);
    else {
        if (mode == 1)
            r = bt_regAuthOn(&btmgr, 1);
        else
            r = bt_regAuthOn(&btmgr, 0);
    }
    if (r == 2)
        ret = 1;
    else if (r == 0)
        ret = 0;
    else
        ret = 5;
    return ret;
}
