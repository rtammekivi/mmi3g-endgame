/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int iso8859_1_To_utf8(const char *src, int len, char *dst, unsigned int dstSize);
int utf8_quotedPrintable_To_utf8(const char *src, int len, char *dst, unsigned int dstSize);
int iso8859_1_quotedPrintable_To_utf8(const char *src, int len, char *dst, unsigned int dstSize);
int base64_To_utf8(const char *src, int len, unsigned char *dst, unsigned int dstSize);
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

void smlp_ConvertValue(char *dst, int dstSize, const char *src, int len, unsigned int encoding,
                       int charset) __asm__("FUN_080b2084");

void smlp_ConvertValue(char *dst, int dstSize, const char *src, int len, unsigned int encoding, int charset)
{
    int fail = 0;
    unsigned int n;
    unsigned int i;

    switch (encoding) {
    case 0:
    case 1:
    case 2:
        if (iso8859_1_To_utf8(src, len, dst, dstSize) != 0)
            fail = 1;
        break;
    case 3:
        if (charset == 1) {
            if (utf8_quotedPrintable_To_utf8(src, len, dst, dstSize) != 0)
                fail = 1;
        } else if (iso8859_1_quotedPrintable_To_utf8(src, len, dst, dstSize) != 0)
            fail = 1;
        break;
    case 4:
        if (base64_To_utf8(src, len, (unsigned char *)dst, dstSize) != 0)
            fail = 1;
        break;
    default:
        fail = 1;
    }
    if (fail == 1) {
        if (dstSize < len) {
            StarRec_PAL_strncpy(dst, src, dstSize - 1);
            dst[dstSize - 1] = 0;
        } else {
            StarRec_PAL_strncpy(dst, src, len);
            dst[len] = 0;
        }
        n = StarRec_PAL_strlen(dst);
        for (i = 0; i < n; i++)
            if (dst[i] < 0) {
                StarRec_PAL_strncpy(dst, src, i);
                break;
            }
    }
}
