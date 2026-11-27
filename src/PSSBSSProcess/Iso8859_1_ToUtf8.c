/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CSet_UTF8_Encode(unsigned int cp, char *out) ;
int Iso8859_1_ToUtf8(const char *src, int len, char *dst, unsigned int *dstLen) __asm__("FUN_08105328");

int Iso8859_1_ToUtf8(const char *src, int len, char *dst, unsigned int *dstLen)
{
    unsigned int n = 0;
    char buf[8];
    char *p;
    char c;

    if (dst == 0)
        *dstLen = 0;
    while (*src != 0 && len != 0) {
        c = *src;
        if (c >= 0) {
            if (dst == 0) {
                src++;
                len--;
                (*dstLen)++;
            } else {
                if (n < *dstLen) {
                    *dst++ = *src++;
                    len--;
                    n++;
                } else
                    return 4;
            }
        } else {
            int rc = CSet_UTF8_Encode((unsigned char)c, buf);
            src++;
            len--;
            if (rc != 0)
                return 1;
            for (p = buf; *p != 0; ) {
                if (dst == 0) {
                    p++;
                    (*dstLen)++;
                } else {
                    if (n < *dstLen) {
                        *dst++ = *p++;
                        n++;
                    } else
                        return 4;
                }
            }
        }
    }
    if (dst == 0) {
        (*dstLen)++;
    } else {
        if (n < *dstLen)
            *dst = 0;
        else
            return 4;
    }
    return 0;
}
