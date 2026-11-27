/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");

void bt_hciInqDone(void) __asm__("FUN_081ec208");

void bt_hciInqDone(void)
{
    bt_glob.f50 &= ~3;
    bt_glob.f30 = 3;
    bt_hciNotifyRegs(4);
}
