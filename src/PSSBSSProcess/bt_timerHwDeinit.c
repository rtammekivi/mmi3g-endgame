/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

extern unsigned char bt_hciState __asm__("d_083d6ee5");

void bt_hciOsDeinit(void) __asm__("FUN_08229560");
void bt_l2Deinit(void) __asm__("FUN_081f7ecc");
void bt_sdpDeinit(void) __asm__("FUN_081f6cc0");

void bt_timerHwDeinit(void) __asm__("FUN_081ebc04");

void bt_timerHwDeinit(void)
{
    bt_hciState = 3;
    bt_hciOsDeinit();
    bt_l2Deinit();
    bt_sdpDeinit();
}
