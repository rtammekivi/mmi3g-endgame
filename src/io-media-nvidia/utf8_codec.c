/* asmtree-cflags: -gcc=2.95 -O1 */
int utf8_encode(const unsigned **src, unsigned char *dst) __asm__("FUN_08079560");
int utf8_decode(const unsigned char *s, unsigned n, unsigned *out) __asm__("FUN_080796c0");

int utf8_encode(const unsigned **src, unsigned char *dst)
{
    unsigned c = *(*src)++;
    unsigned c2;

    if (c <= 0x7f) {
        if (dst)
            *dst = c;
        return c != 0;
    }
    if (c <= 0x7ff) {
        if (dst) {
            dst[0] = (c >> 6) | 0xc0;
            dst[1] = (c & 0x3f) | 0x80;
        }
        return 2;
    }
    if (c <= 0xffff) {
        if (dst) {
            dst[2] = (c & 0x3f) | 0x80;
            dst[1] = ((c >>= 6) & 0x3f) | 0x80;
            dst[0] = (c >>= 6) | 0xe0;
        }
        return 3;
    }
    if (c > 0x10ffff)
        return -1;
    if ((c & ~0x7ff) == 0xd800) {
        if (c > 0xdbff)
            return -1;
        if ((c2 = *(*src)++) & 1)
            return -1;
        c = (((c & 0x7ff) << 10) | (c2 & 0x3ff)) + 0x10000;
    }
    if (dst) {
        dst[3] = (c & 0x3f) | 0x80;
        dst[2] = ((c >>= 6) & 0x3f) | 0x80;
        dst[1] = ((c >>= 6) & 0x3f) | 0x80;
        dst[0] = (c >>= 6) | 0xf0;
    }
    return 4;
}

int utf8_decode(const unsigned char *s, unsigned n, unsigned *out)
{
    unsigned char b;
    unsigned c;
    int len;

    if (n == 0)
        return -1;
    if ((signed char)(b = *s) >= 0) {
        c = b;
        len = c != 0;
    } else {
        if (!((b ^= 0xc0) & 0xe0))
            len = 2;
        else if (!((b ^= 0x20) & 0xf0))
            len = 3;
        else if (!((b ^= 0x10) & 0xf8))
            len = 4;
        else
            return -1;
        if (n < len)
            return -1;
        n = len - 1;
        c = b;
        do {
            if ((b = *++s ^ 0x80) & 0xc0)
                return -1;
            c = (c << 6) | b;
        } while (--n);
        if (c > 0x10ffff || (c & ~0x7ff) == 0xd800)
            return -1;
    }
    if (out)
        *out = c;
    return len;
}
