/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_dlcSendFrame(unsigned char ctl, unsigned char m, unsigned char j) __asm__("FUN_081f5ea0");

int bt_dlcDisc(unsigned char m, unsigned char j) __asm__("FUN_081f7468");

int bt_dlcDisc(unsigned char m, unsigned char j)
{
    int r = bt_dlcSendFrame(83, m, j);

    if (r == 2)
        ((struct bt_ch *)bt_glob.dlc[m][j].ch)->st = 4;
    return r;
}
