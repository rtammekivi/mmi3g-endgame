/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_l2PsmRegister(struct bt_l2Psm *p) __asm__("FUN_08227918");
void bt_rfcL2Event(void) __asm__("FUN_081f89ec");

int bt_rfcL2Register(void) __asm__("FUN_081f7ee8");

int bt_rfcL2Register(void)
{
    bt_glob.rfcPsm.cb = bt_rfcL2Event;
    bt_glob.rfcPsm.f4 = 0;
    bt_glob.rfcPsm.mtu = 0x2a0;
    bt_glob.rfcPsm.f8 = 48;
    if (bt_l2PsmRegister(&bt_glob.rfcPsm) != 0)
        return 1;
    return 0;
}

