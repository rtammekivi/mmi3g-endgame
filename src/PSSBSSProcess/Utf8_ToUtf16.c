/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CSet_UTF8_Decode(const char **src, unsigned int *cp);

int Utf8_ToUtf16(const char *src, char *dst, unsigned int *dstLen) __asm__("FUN_08106758");

int Utf8_ToUtf16(const char *src, char *dst, unsigned int *dstLen)
{
    unsigned int n = 0;
    unsigned int cp;
    unsigned short hi;
    unsigned short lo;
    unsigned int t;
    unsigned int w;
    unsigned int x;
    unsigned int y;

    if (dst == 0)
        *dstLen = 0;
    while (*src != 0) {
        if (CSet_UTF8_Decode(&src, &cp) != 0)
            return 1;
        lo = cp;
        if (cp & 0x1f0000) {
            w = (cp & 0x1f0000) >> 16;
            t = ((w - 1) & 15) << 6;
            x = (cp >> 10) & 63;
            y = cp & 0x3ff;
            hi = t + x + 0xd800;
            lo = y + 0xdc00;
            if (dst == 0)
                *dstLen += 2;
            else {
                if (n >= *dstLen)
                    return 4;
                dst[n++] = hi >> 8;
                if (n >= *dstLen)
                    return 4;
                dst[n++] = hi;
            }
        }
        if (dst == 0)
            *dstLen += 2;
        else {
            if (n >= *dstLen)
                return 4;
            dst[n++] = lo >> 8;
            if (n < *dstLen)
                dst[n++] = lo;
            else
                return 4;
        }
    }
    return 0;
}
