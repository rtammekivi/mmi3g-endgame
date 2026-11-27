/* asmtree-cflags: -gcc=2.95 -O2 */
void FUN_0808f5c0(const unsigned char *src, unsigned char *dst, int len, int swap)
{
    short c;
    unsigned int t;

    if (!src || !dst)
        return;
    while (len > 1) {
        t = src[0] | (unsigned short)(src[1] << 8);
        *(short *)&c = t;
        if (swap)
            c = (t >> 8) | (t << 8);
        src += 2;
        if (c & 0xf800) {
            *dst++ = ((c & 0xf000u) >> 12) | 0xe0;
            *dst++ = ((c & 0xfc0u) >> 6) | 0x80;
            *dst = (c & 0x3f) | 0x80;
        } else if (c & 0x780) {
            *dst++ = ((c & 0x7c0u) >> 6) | 0xc0;
            *dst = (c & 0x3f) | 0x80;
        } else {
            *dst = c;
        }
        dst++;
        len -= 2;
    }
    *dst = 0;
}

