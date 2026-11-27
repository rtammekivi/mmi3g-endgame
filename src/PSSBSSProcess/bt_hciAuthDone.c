/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciCodX {
    char pad0[0x20];
    int f20;
};

extern struct bt_hciCodX bt_hciCodX __asm__("d_083d8e28");

void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");

void bt_hciAuthDone(void) __asm__("FUN_081f2e58");

void bt_hciAuthDone(void)
{
    struct bt_reg *r;

    if (bt_glob.f31 == 0) {
        if (bt_glob.f20d8 == 1) {
            bt_glob.f20d8 = 2;
            bt_glob.evSt = 4;
        } else {
            bt_glob.f20d8 = 0;
            bt_glob.evSt = 3;
        }
    } else {
        if (bt_glob.f20d8 == 1) {
            bt_glob.f20d8 = 0;
            bt_glob.evSt = 3;
        } else {
            bt_glob.f20d8 = 2;
            bt_glob.evSt = 4;
        }
    }
    bt_glob.evVal = bt_hciCodX.f20;
    r = bt_glob.f16c;
    if (r) {
        bt_glob.f16c = 0;
        bt_glob.f30 = 47;
        bt_glob.f34 = r;
        r->cb(&bt_glob.f30);
    }
    if (bt_glob.f31 == 0) {
        bt_glob.f30 = 13;
        bt_hciNotifyRegs(0x1000);
    }
}
