/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CSet_UTF8_Decode(const char **src, unsigned int *cp);
int Utf8_ToIso8859_1(const char *src, char *dst, unsigned int *dstLen, char repl) __asm__("FUN_081053f4");

int Utf8_ToIso8859_1(const char *src, char *dst, unsigned int *dstLen, char repl)
{
    unsigned int out = 0;
    unsigned int cp;
    unsigned char c;

    if (dst == 0)
        *dstLen = 0;
    while (*src != 0) {
        if (*src >= 0) {
            if (dst == 0) {
                (*dstLen)++;
                src++;
            } else if (out < *dstLen) {
                *dst++ = *src++;
                out++;
            } else
                return 4;
        } else {
            if (CSet_UTF8_Decode(&src, &cp) != 0)
                return 1;
            c = cp <= 0xff ? cp : repl;
            if (dst == 0)
                (*dstLen)++;
            else if (out < *dstLen) {
                *dst++ = c;
                out++;
            } else
                return 4;
        }
    }
    if (dst == 0)
        (*dstLen)++;
    else if (out < *dstLen)
        *dst = 0;
    else
        return 4;
    return 0;
}
