/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int hex2bin(const char *hex, char *out);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
int shiftJIS_To_utf8(const char *src, int len, char *dst, unsigned int dstSize);

static int ShiftJIS_QuotedPrintableToUtf8(const char *src, int len, char *dst, unsigned int *dstLen)
{
    char out = 0;
    char hex[3];
    unsigned int n = 0;
    char *buf;
    const char *p;
    int l;
    int rc;

    if (src == 0)
        return 3;
    if (len < 0)
        return 2;
    if (dst == 0) {
        *dstLen = 0;
        return 0;
    }
    buf = internStarRec_PAL_calloc(len + 1, 1);
    if (buf == 0)
        return 1;
    hex[2] = 0;
    while (*src != 0 && len != 0) {
        if (*src == '=') {
            p = src + 1;
            l = len - 1;
            rc = 0;
            if (*p != 0 && l != 0) {
                hex[0] = *p++;
                l--;
                if (*p != 0 && l != 0) {
                    hex[1] = *p++;
                    l--;
                    rc = 1;
                }
            }
            if (rc) {
                if (hex[0] == '\r' && hex[1] == '\n') {
                    src += 2;
                    len -= 2;
                    rc = 1;
                } else
                    rc = hex2bin(hex, &out);
            } else
                return 1;
            if (rc == 0) {
                src = p;
                len = l;
                buf[n] = out; n++;
            } else {
                src++;
                len--;
            }
        } else {
            buf[n] = *src; n++;
            src++;
            len--;
        }
    }
    if (shiftJIS_To_utf8(buf, n, dst, *dstLen) != 0)
        return 1;
    if (buf != 0)
        internStarRec_PAL_free(buf);
    return 0;
}

int shift_jis_quotedPrintable_To_utf8(const char *src, int len, char *dst, unsigned int dstSize)
{
    int rc;

    if (src == 0 || dst == 0)
        return 3;
    rc = ShiftJIS_QuotedPrintableToUtf8(src, len, dst, &dstSize);
    if (rc != 0) {
        *dst = 0;
        return rc;
    }
    return 0;
}
