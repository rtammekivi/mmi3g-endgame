/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");

void sdp_putUuid32(unsigned char *src, unsigned short len, unsigned char *dst) __asm__("FUN_081fa888");

void sdp_putUuid32(unsigned char *src, unsigned short len, unsigned char *dst)
{
    if (len == 2) {
        *dst++ = 0;
        *dst++ = 0;
        *dst++ = *src++;
        *dst = *src;
    } else
        bt_memcpy(dst, src, 4);
}
