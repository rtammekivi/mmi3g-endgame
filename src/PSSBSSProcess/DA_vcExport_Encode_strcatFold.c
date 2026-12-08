/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

int DA_vcExport_Encode_strcatFold(char *dst, const char *src) __asm__("FUN_080be48c");

int DA_vcExport_Encode_strcatFold(char *dst, const char *src)
{
    int ret = 0;
    unsigned int n = 0;
    unsigned int len;
    char *p;
    const char *q;

    if (src == 0)
        ret = 1;
    else if (dst == 0)
        ret = 1;
    else {
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("" : : "r" (src));
        len = StarRec_PAL_strlen(src);
        p = dst + StarRec_PAL_strlen(dst);
        q = src;
        for (; len != 0; len--) {
            if (n != 0 && n % 75 == 0) {
                *p++ = '\r';
                *p++ = '\n';
                *p++ = ' ';
            }
            *p++ = *q++;
            n++;
        }
    }
    return ret;
}
