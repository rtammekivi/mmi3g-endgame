/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
unsigned int strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_UTF8_strlen(const char *s);
int shiftJIS_To_utf8(const char *src, int srcLen, char *dst, int dstSize);
int iso8859_1_To_utf8(const char *src, int srcLen, char *dst, int dstSize);
int shift_jis_quotedPrintable_To_utf8(const char *src, int srcLen, char *dst, int dstSize);
int utf8_quotedPrintable_To_utf8(const char *src, int srcLen, char *dst, int dstSize);
int iso8859_1_quotedPrintable_To_utf8(const char *src, int srcLen, char *dst, int dstSize);
int base64_To_utf8(const char *src, int srcLen, char *dst, int dstSize);

void dproto_Convert(char *dst, int dstSize, const char *src, int srcLen, unsigned int enc, int charset, int target) __asm__("FUN_080b0060");

void dproto_Convert(char *dst, int dstSize, const char *src, int srcLen, unsigned int enc, int charset, int target)
{
    int err;
    unsigned int n;
    unsigned int i;

    if (dst == 0)
        return;
    if (src == 0)
        return;
    err = 0;
    switch (enc) {
    case 0:
    case 1:
        if (charset == 3) {
            if (shiftJIS_To_utf8(src, srcLen, dst, dstSize) != 0)
                err = 1;
        } else if (charset == 1) {
            if (StarRec_PAL_strncpy(dst, src, srcLen) == 0)
                err = 1;
            else {
                dst[srcLen] = 0;
                StarRec_UTF8_strlen(dst);
            }
        } else if (target == 3) {
            if (shiftJIS_To_utf8(src, srcLen, dst, dstSize) != 0)
                err = 1;
        } else if (iso8859_1_To_utf8(src, srcLen, dst, dstSize) != 0)
            err = 1;
        break;
    case 2:
        if (charset == 3) {
            if (shiftJIS_To_utf8(src, srcLen, dst, dstSize) != 0)
                err = 1;
        } else if (target == 3) {
            if (shiftJIS_To_utf8(src, srcLen, dst, dstSize) != 0)
                err = 1;
        } else if (iso8859_1_To_utf8(src, srcLen, dst, dstSize) != 0)
            err = 1;
        break;
    case 3:
        if (charset == 3) {
            if (shift_jis_quotedPrintable_To_utf8(src, srcLen, dst, dstSize) != 0)
                err = 1;
        } else if (charset == 1) {
            if (utf8_quotedPrintable_To_utf8(src, srcLen, dst, dstSize) != 0)
                err = 1;
        } else if (target == 3) {
            if (shift_jis_quotedPrintable_To_utf8(src, srcLen, dst, dstSize) != 0)
                err = 1;
        } else if (iso8859_1_quotedPrintable_To_utf8(src, srcLen, dst, dstSize) != 0)
            err = 1;
        break;
    case 4:
        if (charset == 3) {
            if (shiftJIS_To_utf8(src, srcLen, dst, dstSize) != 0)
                err = 1;
        } else if (base64_To_utf8(src, srcLen, dst, dstSize) != 0)
            err = 1;
        break;
    default:
        if (charset == 3) {
            if (shiftJIS_To_utf8(src, srcLen, dst, dstSize) != 0)
                err = 1;
        } else
            err = 1;
        break;
    }
    if (err == 1) {
        if (dstSize < srcLen) {
            StarRec_PAL_strncpy(dst, src, dstSize - 1);
            dst[dstSize - 1] = 0;
        } else {
            StarRec_PAL_strncpy(dst, src, srcLen);
            dst[srcLen] = 0;
        }
        n = strlen(dst);
        for (i = 0; i < n; i++) {
            if (dst[i] < 0) {
                StarRec_PAL_strncpy(dst, src, i);
                break;
            }
        }
    }
}
