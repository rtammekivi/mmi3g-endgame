/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciTmr {
    char pad0[0x20];
    int f20;
};

struct bt_hciTmr2 {
    char pad0[0x14];
    int f14;
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");
extern struct bt_hciTmr2 bt_hciTmrB __asm__("d_083d6dac");

void bt_hciKick(void) __asm__("FUN_081ebc34");

void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciClear(void)
{
    bt_hciTmrA.f20 = 0;
    bt_hciTmrB.f14 = 0;
    bt_hciKick();
}
