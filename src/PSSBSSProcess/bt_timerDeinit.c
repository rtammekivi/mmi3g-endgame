/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

void bt_timerThreadStop(void) __asm__("FUN_081e9d64");
void bt_timerHwDeinit(void) __asm__("FUN_081ebc04");

void bt_timerDeinit(void) __asm__("FUN_081e9968");

void bt_timerDeinit(void)
{
    bt_timerThreadStop();
    bt_timerHwDeinit();
}
