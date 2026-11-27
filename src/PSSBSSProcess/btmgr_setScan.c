/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

int bt_scanPage(unsigned char mode, int a) __asm__("FUN_081f0264");
int bt_scanInquiry(unsigned char mode, int a) __asm__("FUN_081f00d4");

int btmgr_setScan(unsigned char mode) __asm__("FUN_082028c4");

int btmgr_setScan(unsigned char mode)
{
    int ret = 5;
    int a;
    int b;

    if (btmgr.busy != 0)
        return 2;
    a = bt_scanPage(mode, 0);
    b = bt_scanInquiry(mode, 0);
    if (a == 18 || b == 18)
        ret = 5;
    else if (a == 22 || b == 22)
        ret = 5;
    else if (a == 19 || b == 19)
        ret = 2;
    else if (b == 2)
        ret = 1;
    else if (b == 0) {
        if (a != 0) {
            if (a == 2)
                ret = 1;
        } else
            ret = 0;
    }
    return ret;
}
