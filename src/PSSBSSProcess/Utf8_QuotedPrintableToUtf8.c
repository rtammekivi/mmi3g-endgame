/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int hex2bin(const char *hex, char *out);
int CSet_UTF8_Encode(unsigned int c, char *utf8);

int Utf8_QuotedPrintableToUtf8(const char *src, int len, char *dst, unsigned int *dstLen) __asm__("FUN_081055bc");
int Iso8859_1_QuotedPrintableToUtf8(const char *src, int len, char *dst, unsigned int *dstLen) __asm__("FUN_081056f0");
int Iso8859_15_QuotedPrintableToUtf8(const char *src, int len, char *dst, unsigned int *dstLen) __asm__("FUN_0810584c");

int Utf8_QuotedPrintableToUtf8(const char *src, int len, char *dst, unsigned int *dstLen)
{
    char out = 0;
    char hex[3];
    unsigned int n = 0;
    const char *p;
    int l;
    int rc;
    char c;

    if (dst == 0)
        *dstLen = 0;
    hex[2] = 0;
    while (*src != 0 && len != 0) {
        c = *src;
        if (c < 0)
            return 1;
        if (c == '=') {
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
            if (!rc)
                return 1;
            if (hex[0] == '\r' && hex[1] == '\n') {
                src += 2;
                len -= 2;
                rc = 1;
            } else
                rc = hex2bin(hex, &out);
            if (rc == 0) {
                src = p;
                len = l;
                if (dst == 0)
                    (*dstLen)++;
                else if (n < *dstLen) {
                    *dst++ = out;
                    n++;
                } else
                    return 4;
            } else {
                src++;
                len--;
            }
        } else {
            if (dst == 0) {
                (*dstLen)++;
                src++;
                len--;
            } else if (n < *dstLen) {
                *dst++ = *src;
                src++;
                len--;
                n++;
            } else
                return 4;
        }
    }
    if (dst == 0)
        (*dstLen)++;
    else if (n < *dstLen)
        *dst = 0;
    else
        return 4;
    return 0;
}

int Iso8859_1_QuotedPrintableToUtf8(const char *src, int len, char *dst, unsigned int *dstLen)
{
    char out = 0;
    char utf8[8];
    char hex[3];
    unsigned int n = 0;
    const char *p;
    int l;
    int rc;
    char c;

    if (dst == 0)
        *dstLen = 0;
    hex[2] = 0;
    while (*src != 0 && len != 0) {
        c = *src;
        if (c < 0)
            return 1;
        if (c == '=') {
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
            if (!rc)
                return 1;
            if (hex[0] == '\r' && hex[1] == '\n') {
                src += 2;
                len -= 2;
                rc = 1;
            } else
                rc = hex2bin(hex, &out);
            if (rc == 0) {
                src = p;
                len = l;
                if (CSet_UTF8_Encode((unsigned char)out, utf8) != 0)
                    return 1;
                p = utf8;
                while (*p != 0) {
                    if (dst == 0) {
                        (*dstLen)++;
                        p++;
                    } else if (n < *dstLen) {
                        *dst++ = *p++;
                        n++;
                    } else
                        return 4;
                }
            } else {
                src++;
                len--;
            }
        } else {
            if (dst == 0) {
                (*dstLen)++;
                src++;
                len--;
            } else if (n < *dstLen) {
                *dst++ = *src;
                src++;
                len--;
                n++;
            } else
                return 4;
        }
    }
    if (dst == 0)
        (*dstLen)++;
    else if (n < *dstLen)
        *dst = 0;
    else
        return 4;
    return 0;
}

int Iso8859_15_QuotedPrintableToUtf8(const char *src, int len, char *dst, unsigned int *dstLen)
{
    char out = 0;
    char utf8[8];
    char hex[3];
    unsigned int n = 0;
    const char *p;
    int l;
    int rc;
    char c;
    unsigned int u;

    if (dst == 0)
        *dstLen = 0;
    hex[2] = 0;
    while (*src != 0 && len != 0) {
        c = *src;
        if (c < 0)
            return 1;
        if (c == '=') {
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
            if (!rc)
                return 1;
            if (hex[0] == '\r' && hex[1] == '\n') {
                src += 2;
                len -= 2;
                rc = 1;
            } else
                rc = hex2bin(hex, &out);
            if (rc == 0) {
                src = p;
                len = l;
                if ((unsigned char)out == 0xa4)
                    u = 0x20ac;
                else if ((unsigned char)out == 0xa6)
                    u = 0x160;
                else if ((unsigned char)out == 0xa8)
                    u = 0x161;
                else if ((unsigned char)out == 0xb4)
                    u = 0x17d;
                else if ((unsigned char)out == 0xb8)
                    u = 0x17e;
                else if ((unsigned char)out == 0xbc)
                    u = 0x152;
                else if ((unsigned char)out == 0xbd)
                    u = 0x153;
                else if ((unsigned char)out == 0xbe)
                    u = 0x178;
                else
                    u = (unsigned char)out;
                if (CSet_UTF8_Encode(u, utf8) != 0)
                    return 1;
                p = utf8;
                while (*p != 0) {
                    if (dst == 0) {
                        (*dstLen)++;
                        p++;
                    } else if (n < *dstLen) {
                        *dst++ = *p++;
                        n++;
                    } else
                        return 4;
                }
            } else {
                src++;
                len--;
            }
        } else {
            if (dst == 0) {
                (*dstLen)++;
                src++;
                len--;
            } else if (n < *dstLen) {
                *dst++ = *src;
                src++;
                len--;
                n++;
            } else
                return 4;
        }
    }
    if (dst == 0)
        (*dstLen)++;
    else if (n < *dstLen)
        *dst = 0;
    else
        return 4;
    return 0;
}
