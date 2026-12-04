/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CSet_UTF8_Encode(unsigned int cp, char *out);

int Utf16_ToUtf8(const char *src, int len, char *dst, unsigned int *dstLen) __asm__("FUN_08106834");

int Utf16_ToUtf8(const char *src, int len, char *dst, unsigned int *dstLen)
{
    unsigned int out = 0;
    int i;
    unsigned int cp;
    char c;
    char *p;
    int ta;
    int tb;
    register int tc __asm__ ("r0");
    register char raw __asm__ ("r1");
    char buf[8];

    if (dst == 0)
        *dstLen = 0;
    if (len & 1)
        return 1;
    for (i = 0; i < len; i += 2) {
        c = *src;
        if ((c & 0xfc) != 0xd8) {
            cp = ((unsigned char)c << 8) + (unsigned char)src[1];
            src += 2;
        } else {
            i += 2;
            if (i < len) {
                cp = ((((c << 2) & 12) | ((src[1] >> 6) & 3)) + 1) << 16;
                ta = ((unsigned char)src[1] & 0x3f) << 10;
                tb = ((unsigned char)src[2] & 3) << 8;
                cp |= ta;
                cp |= tb;
                raw = src[3];
                tc = (unsigned char)raw;
                cp |= tc;
                src += 4;
            } else
                return 4;
        }
        if (CSet_UTF8_Encode(cp, buf) != 0)
            return 1;
        p = buf;
        while (*p != 0) {
            if (dst == 0) {
                (*dstLen)++;
                p++;
            } else if (out < *dstLen)
                dst[out++] = *p++;
            else
                return 4;
        }
    }
    if (dst == 0)
        (*dstLen)++;
    else if (out < *dstLen)
        dst[out] = 0;
    else
        return 4;
    return 0;
}
