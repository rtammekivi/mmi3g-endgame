/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
extern const char str_hex02[] __asm__("s_083074dc");

int AT_HexEncode(char *dst, const char *src) __asm__("FUN_081194bc");

int AT_HexEncode(char *dst, const char *src)
{
    int i = 0;

    while (src[i / 2] != 0) {
        StarRec_PAL_sprintf(dst + i, str_hex02, (unsigned char)src[i / 2]);
        i += 2;
    }
    dst[i] = 0;
    return i;
}
