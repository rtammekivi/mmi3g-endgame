/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct bt_coreTimer {
    char pad0[0x14];
    int f14;
};

extern struct bt_coreTimer bt_coreTimer __asm__("d_083d91a8");

void bt_coreKick(void) __asm__("FUN_081eab98");

void bt_coreRestart(void) __asm__("FUN_081ea298");

void bt_coreRestart(void)
{
    bt_coreTimer.f14 = 0;
    bt_coreKick();
}
