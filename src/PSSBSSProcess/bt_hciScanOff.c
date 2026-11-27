/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");

void bt_hciScanOff(void) __asm__("FUN_081ec1d0");

void bt_hciScanOff(void)
{
    if (!(bt_glob.f50 & 2))
        bt_glob.f50 &= ~1;
    bt_glob.f30 = 2;
    bt_hciNotifyRegs(2);
}
