/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void sbc_clear(void *p) __asm__("FUN_08215ba8");

void sbc_clear(void *p)
{
    bt_memset(p, 0, 0xbb4);
}
