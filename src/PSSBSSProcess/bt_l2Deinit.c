/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void bt_rfcDeinitState(void) __asm__("FUN_081f8c2c");
void bt_rfcNop(void) __asm__("FUN_081f7f38");

void bt_l2Deinit(void) __asm__("FUN_081f7ecc");

void bt_l2Deinit(void)
{
    bt_rfcDeinitState();
    bt_rfcNop();
}
