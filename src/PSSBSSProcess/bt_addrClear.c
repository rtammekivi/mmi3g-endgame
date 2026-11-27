/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");

extern const unsigned char bt_addrNull[6] __asm__("s_08386dec");

void *bt_addrClear(unsigned char *addr) __asm__("FUN_08200f2c");

void *bt_addrClear(unsigned char *addr)
{
    return StarRec_PAL_memcpy(addr, bt_addrNull, 6);
}
