/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern const char utf8_trailing[256] __asm__("d_082a6e30");
extern const unsigned long utf8_offsets[6] __asm__("d_082a6f30");

int utf8_legal(const unsigned char *s, int len) __asm__("FUN_080ba860");
int utf8_to_utf16(const unsigned char *src, unsigned short *dst, int n) __asm__("FUN_080b5be0");

int utf8_to_utf16(const unsigned char *src, unsigned short *dst, int n)
{
    const unsigned char *end;
    unsigned short *start, *lim;

    if (dst == 0 || n == 0)
        return 0;
    *dst = 0;
    if (src == 0)
        return 0;
    if (n == 1)
        return 1;
    end = src;
    while (*end)
        end++;
    lim = dst + n - 1;
    start = dst;
    while (*src) {
        unsigned long ch;
        unsigned short extra = utf8_trailing[*src];

        if (src + extra >= end) {
            *start = 0;
            return 0;
        }
        if (!utf8_legal(src, extra + 1))
            goto bad;
        ch = 0;
        switch (extra) {
        case 3:
            ch += *src++;
            ch <<= 6;
        case 2:
            ch += *src++;
            ch <<= 6;
        case 1:
            ch += *src++;
            ch <<= 6;
        case 0:
            ch += *src++;
        }
        ch -= utf8_offsets[extra];
        if (dst >= lim)
            break;
        if (ch <= 0xffff) {
            if (ch >= 0xd800 && ch <= 0xdfff) {
                *start = 0;
                return 0;
            }
            *dst = ch;
        } else if (ch > 0x10ffff) {
            register int z __asm__("r2") = 0;

            __asm__ volatile ("" : : : "r9");
            *start = z;
            goto fail;
        } else {
            unsigned short *t = dst + 1;

            if (t >= lim)
                break;
            ch -= 0x10000;
            *dst = (ch >> 10) + 0xd800;
            *t = (ch & 0x3ff) + 0xdc00;
            dst = t;
        }
        dst++;
    }
    if (0) {
bad:
        __asm__ volatile ("" : : : "r12");
        *start = 0;
        __asm__ volatile ("" : : : "r8", "r9", "r10", "r11", "r12", "r13", "r14");
fail:
        return 0;
    }
    *dst = 0;
    return 1;
}
