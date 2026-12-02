#include "../libpdiparser/pdi.h"
#include "../libpdiparser/sjis.h"

int CSet_UTF8_Decode(const char **pos, unsigned int *code);
int CSet_UTF8_Encode(unsigned int code, char *out);
int StarRec_UTF8_strlen(const char *text);
int shiftJIS_To_utf8(const char *src, int len, char *dst, unsigned int size);

static unsigned char PDI_Base64Char(unsigned char v)
{
    if (v <= 25)
        return (v + 'A') & 0x7f;
    if (v <= 51)
        return (v + 'a' - 26) & 0x7f;
    if (v <= 61)
        return (v + '0' - 52) & 0x7f;
    if (v == 62)
        return '+';
    if (v == 63)
        return '/';
    return 0;
}

static int PDI_Base64Encode(const unsigned char *src, unsigned int len, char *dst, unsigned int *size)
{
    unsigned char v = 0;
    unsigned char carry = 0;
    unsigned int state = 0;
    unsigned int pos = 0;
    unsigned int i;

    if (dst == NULL)
        *size = 0;
    for (i = 0; i < len; ) {
        switch (state) {
        case 0: {
            unsigned char c = *src++;
            carry = c & 0x03;
            carry <<= 4;
            v = c >> 2;
            state++;
            i++;
            break;
        }
        case 1: {
            unsigned char c = *src++;
            v = (c >> 4) | carry;
            carry = (c & 0x0f) << 2;
            state++;
            i++;
            break;
        }
        case 2: {
            unsigned char c = *src++;
            v = (((c & 0xc0) >> 6) & 0x03) | carry;
            carry = c & 0x3f;
            state++;
            i++;
            break;
        }
        case 3:
            v = carry;
            state = 0;
            break;
        }
        if (dst == NULL) {
            (*size)++;
        } else if (pos < *size) {
            *dst++ = PDI_Base64Char(v);
            pos++;
        } else {
            return 4;
        }
    }
    if (state != 0) {
        if (dst == NULL) {
            (*size)++;
        } else if (pos < *size) {
            *dst++ = PDI_Base64Char(carry);
            pos++;
        } else {
            return 4;
        }
        while (state <= 2) {
            if (dst == NULL) {
                (*size)++;
            } else if (pos < *size) {
                *dst++ = '=';
                pos++;
            } else {
                return 4;
            }
            state++;
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        *dst = '\0';
    } else {
        return 4;
    }
    return 0;
}

static int PDI_Base64Decode(const char *src, int len, unsigned char *dst, unsigned int *size)
{
    unsigned int carry = 0;
    int state = 3;
    unsigned int pos = 0;
    unsigned int c;
    unsigned int v;

    if (dst == NULL)
        *size = 0;
    if (len > 0 && (len & 3) != 1)
        return 1;
    while (*src != '\0' && len != 0 && *src != '=') {
        c = (unsigned char)*src++;
        len--;
        if (c <= '/') {
            if (c != '+')
                return 1;
            v = 62;
        } else if (c <= '9') {
            v = (c + 4) & 0x3f;
        } else if (c <= '@') {
            return 1;
        } else if (c <= 'Z') {
            v = (c - 'A') & 0x3f;
        } else if (c <= '`') {
            return 1;
        } else if (c <= 'z') {
            v = (c - 'a' + 26) & 0x3f;
        } else {
            return 1;
        }
        switch (state) {
        case 0:
            c = (v >> 4) | carry;
            carry = (v & 0x0f) << 4;
            state++;
            break;
        case 1:
            c = (v >> 2) | carry;
            carry = (v & 0x03) << 6;
            state++;
            break;
        case 2:
            c = carry | v;
            state++;
            break;
        case 3:
            carry = v << 2;
            state = 0;
            break;
        }
        if (state != 0) {
            if (dst == NULL) {
                (*size)++;
            } else {
                if (pos < *size) {
                    *dst++ = c;
                    pos++;
                } else {
                    return 4;
                }
            }
        }
    }
    return 0;
}

int utf8_To_base64(const unsigned char *src, unsigned int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Base64Encode(src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_To_base64_size(const unsigned char *src, unsigned int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Base64Encode(src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int base64_To_utf8(const char *src, int len, unsigned char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Base64Decode(src, len, dst, &size);
        if (err != 0) {
            *dst = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int base64_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Base64Decode(src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int bin2hex(const char *src, int len, char *dst)
{
    int ret = 3;
    int c;
    unsigned char hi;
    unsigned char lo;

    if (src == NULL || dst == NULL)
        return ret;
    for (; len != 0; len--) {
        c = *src++;
        hi = (c & 0xf0) >> 4;
        lo = c & 0x0f;
        if (hi < 10)
            *dst = hi + '0';
        else
            *dst = hi + '7';
        dst++;
        if (lo < 10)
            *dst = lo + '0';
        else
            *dst = lo + '7';
        dst++;
    }
    *dst = '\0';
    return 0;
}

int hex2bin(const char *src, unsigned char *dst)
{
    unsigned char hi;
    unsigned char lo;

    if (src == NULL || dst == NULL)
        return 3;
    while (*src != '\0') {
        hi = *src++;
        if (hi > 'z')
            return 1;
        if (hi > '`')
            hi -= 87;
        else if (hi > 'Z')
            return 1;
        else if (hi > '@')
            hi -= 55;
        else if (hi > '9')
            return 1;
        else if (hi > ')')
            hi -= 48;
        else
            return 1;
        if (src == NULL)
            return 4;
        lo = *src++;
        if (lo > 'z')
            return 1;
        if (lo > '`')
            lo -= 87;
        else if (lo > 'Z')
            return 1;
        else if (lo > '@')
            lo -= 55;
        else if (lo > '9')
            return 1;
        else if (lo > ')')
            lo -= 48;
        else
            return 1;
        *dst++ = lo | (hi << 4);
    }
    return 0;
}

const unsigned char gsm_escape_chars[] = "\n\024()/<=>@e";
const short gsm_escape_codes[] = {
    0x000c, 0x005e, 0x007b, 0x007d, 0x005c, 0x005b, 0x007e, 0x005d, 0x007c, 0x20ac
};
const short gsm_7b[] = { 0x00e4, 0x00f6, 0x00f1, 0x00fc, 0x00e0 };
const short gsm_5b[] = { 0x00c4, 0x00d6, 0x00d1, 0x00dc, 0x00a7, 0x00bf };
const short gsm_00[] = {
    0x0040, 0x00a3, 0x0024, 0x00a5, 0x00e8, 0x00e9, 0x00f9, 0x00ec,
    0x00f2, 0x00e7, 0x000a, 0x00d8, 0x00f8, 0x000d, 0x00c5, 0x00e5,
    0x0394, 0x005f, 0x03a6, 0x0393, 0x039b, 0x03a9, 0x03a0, 0x03a8,
    0x03a3, 0x0398, 0x039e, 0x00a0, 0x00c6, 0x00e6, 0x00df, 0x00c9
};
const short gsm_specials[] = { 0x2018, 0x2019, 0x00a3, 0x20ac, 0x20af };

static int PDI_GsmToUtf8(const char *src, unsigned int len, char *dst, unsigned int *size)
{
    unsigned int pos = 0;
    unsigned int i;
    unsigned int j;
    unsigned short code;
    char buf[8];

    if (dst == NULL)
        *size = 0;
    for (i = 0; i < len; i++) {
        code = 0;
        if ((unsigned char)src[i] <= 31) {
            if (src[i] == 27 && i < len - 1) {
                for (j = 0; j <= 9; j++) {
                    if (src[i + 1] == gsm_escape_chars[j]) {
                        i++;
                        code = gsm_escape_codes[j];
                        break;
                    }
                }
            }
            if (code == 0)
                code = gsm_00[(int)src[i]];
        } else if ((unsigned char)src[i] <= 'Z') {
            switch (src[i]) {
            case '$':
                code = 0xa4;
                break;
            case '@':
                code = 0xa1;
                break;
            default:
                code = 0;
                break;
            }
        } else if ((unsigned char)src[i] <= '`') {
            code = gsm_5b[src[i] - 0x5b];
        } else if ((unsigned char)src[i] > 'z') {
            if (src[i] < 0)
                return 1;
            code = gsm_7b[src[i] - 0x7b];
        }
        if (code != 0) {
            if (CSet_UTF8_Encode(code, buf) != 0)
                return 1;
            j = 0;
            while (buf[j] != '\0') {
                if (dst == NULL) {
                    j++;
                    (*size)++;
                } else if (pos < *size) {
                    dst[pos++] = buf[j++];
                } else {
                    dst[pos] = '\0';
                    return 4;
                }
            }
        } else {
            if (dst == NULL) {
                (*size)++;
            } else if (pos < *size) {
                dst[pos++] = src[i];
            } else {
                return 4;
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        dst[pos] = '\0';
    } else {
        return 4;
    }
    return 0;
}

static int PDI_Utf8ToGsm(const char *src, char *dst, unsigned int *size, char repl)
{
    unsigned int pos = 0;
    unsigned char gsm = 0;
    unsigned short code;
    unsigned char j;
    unsigned int ucs;

    if (dst == NULL)
        *size = 0;
    while (*src != '\0') {
        code = 0;
        if (*src >= 0) {
            unsigned char u = *src;
            if (u <= 31) {
                code = u;
                src++;
            } else if (u <= 'Z') {
                switch (u) {
                case '$':
                    gsm = 2;
                    src++;
                    break;
                case '@':
                    gsm = 0;
                    src++;
                    break;
                default:
                    gsm = *src++;
                    break;
                }
            } else if (u <= '`') {
                code = u;
                src++;
            } else if (u <= 'z') {
                gsm = u;
                src++;
            } else {
                code = u;
                src++;
            }
        } else {
            if (CSet_UTF8_Decode(&src, &ucs) != 0)
                return 1;
            if (ucs > 0xffff)
                ucs = 0xffff - 2;
            code = ucs;
        }
        if (code != 0) {
            gsm = 0;
            for (j = 0; j < 32; j++) {
                if ((unsigned short)gsm_00[j] == code) {
                    gsm = j;
                    break;
                }
            }
            if (gsm == 0) {
                for (j = 0; j < 6; j++) {
                    if ((unsigned short)gsm_5b[j] == code) {
                        gsm = j + 0x5b;
                        break;
                    }
                }
            }
            if (gsm == 0) {
                for (j = 0; j < 5; j++) {
                    if ((unsigned short)gsm_7b[j] == code) {
                        gsm = j + 0x7b;
                        break;
                    }
                }
            }
            if (gsm == 0) {
                for (j = 0; j < 10; j++) {
                    if ((unsigned short)gsm_escape_codes[j] == code) {
                        gsm = gsm_escape_chars[j];
                        if (dst == NULL) {
                            (*size)++;
                        } else if (pos < *size) {
                            dst[pos++] = 27;
                        } else {
                            return 4;
                        }
                        break;
                    }
                }
            }
            if (gsm == 0) {
                if (code == 0xa1)
                    gsm = '@';
                else if (code == 0xa4)
                    gsm = '$';
                else
                    gsm = repl;
            }
        }
        if (dst == NULL) {
            (*size)++;
        } else if (pos < *size) {
            dst[pos++] = gsm;
        } else {
            return 4;
        }
    }
    return 0;
}

static int PDI_GsmToUtf8N(const char *src, int len, char *dst, unsigned int *size)
{
    unsigned int pos = 0;
    unsigned int j;
    unsigned char c;
    unsigned short code;
    char buf[8];

    if (dst == NULL)
        *size = 0;
    while (*src != '\0' && len != 0) {
        c = *src++;
        len--;
        code = 0;
        if (c <= 31) {
            if (c == 27 && *src != '\0') {
                for (j = 0; j <= 9; j++) {
                    if (*src == gsm_escape_chars[j]) {
                        src++;
                        len--;
                        code = gsm_escape_codes[j];
                        break;
                    }
                }
            }
            if (code == 0)
                code = gsm_00[c];
        } else if (c <= 'Z') {
            switch (c) {
            case '$':
                code = 0xa4;
                break;
            case '@':
                code = 0xa1;
                break;
            default:
                code = 0;
                break;
            }
        } else if (c <= '`') {
            code = gsm_5b[c - 0x5b];
        } else if (c > 'z') {
            if ((signed char)c >= 0) {
                code = gsm_7b[c - 0x7b];
            } else if (c == 0x80) {
                code = '@';
            } else {
                return 1;
            }
        }
        if (code != 0) {
            if (CSet_UTF8_Encode(code, buf) != 0)
                return 1;
            j = 0;
            while (buf[j] != '\0') {
                if (dst == NULL) {
                    j++;
                    (*size)++;
                } else if (pos < *size) {
                    dst[pos++] = buf[j++];
                } else {
                    dst[pos] = '\0';
                    return 4;
                }
            }
        } else {
            if (dst == NULL) {
                (*size)++;
            } else if (pos < *size) {
                dst[pos++] = c;
            } else {
                return 4;
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        dst[pos] = '\0';
    } else {
        return 4;
    }
    return 0;
}

static int PDI_Utf8ToGsmZ(const char *src, char *dst, unsigned int *size, char repl)
{
    unsigned int pos = 0;
    unsigned char gsm = 0;
    unsigned short code;
    unsigned char j;
    unsigned int ucs;

    if (dst == NULL)
        *size = 0;
    while (*src != '\0') {
        code = 0;
        if (*src >= 0) {
            unsigned char u = *src;
            if (u <= 31) {
                code = u;
                src++;
            } else if (u <= 'Z') {
                switch (u) {
                case '$':
                    gsm = 2;
                    src++;
                    break;
                case '@':
                    gsm = 0x80;
                    src++;
                    break;
                default:
                    gsm = *src++;
                    break;
                }
            } else if (u <= '`') {
                code = u;
                src++;
            } else if (u <= 'z') {
                gsm = u;
                src++;
            } else {
                code = u;
                src++;
            }
        } else {
            if (CSet_UTF8_Decode(&src, &ucs) != 0)
                return 1;
            if (ucs > 0xffff)
                ucs = 0xffff - 2;
            code = ucs;
        }
        if (code != 0) {
            gsm = 0;
            for (j = 0; j < 32; j++) {
                if ((unsigned short)gsm_00[j] == code) {
                    gsm = j;
                    break;
                }
            }
            if (gsm == 0) {
                for (j = 0; j < 6; j++) {
                    if ((unsigned short)gsm_5b[j] == code) {
                        gsm = j + 0x5b;
                        break;
                    }
                }
            }
            if (gsm == 0) {
                for (j = 0; j < 5; j++) {
                    if ((unsigned short)gsm_7b[j] == code) {
                        gsm = j + 0x7b;
                        break;
                    }
                }
            }
            if (gsm == 0) {
                for (j = 0; j < 10; j++) {
                    if ((unsigned short)gsm_escape_codes[j] == code) {
                        gsm = gsm_escape_chars[j];
                        if (dst == NULL) {
                            (*size)++;
                        } else if (pos < *size) {
                            dst[pos++] = 27;
                        } else {
                            return 4;
                        }
                        break;
                    }
                }
            }
            if (gsm == 0) {
                if (code == 0xa1)
                    gsm = '@';
                else if (code == 0xa4)
                    gsm = '$';
                else
                    gsm = repl;
            }
        }
        if (dst == NULL) {
            (*size)++;
        } else if (pos < *size) {
            dst[pos++] = gsm;
        } else {
            return 4;
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        dst[pos] = '\0';
    } else {
        return 4;
    }
    return 0;
}

int gsm_To_utf8(const char *src, unsigned int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_GsmToUtf8(src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int gsm_To_utf8_size(const char *src, unsigned int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_GsmToUtf8(src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_To_gsm(const char *src, char *dst, unsigned int size, char repl)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToGsm(src, dst, &size, repl);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_To_gsm_size(const char *src, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToGsm(src, NULL, size, ' ');
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int gsm0_To_utf8(const char *src, int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_GsmToUtf8N(src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int gsm0_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_GsmToUtf8N(src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_To_gsm0(const char *src, char *dst, unsigned int size, char repl)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToGsmZ(src, dst, &size, repl);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_To_gsm0_size(const char *src, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToGsmZ(src, NULL, size, ' ');
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

static int PDI_Latin1ToUtf8(const char *src, int len, char *dst, unsigned int *size)
{
    unsigned int pos = 0;
    char *p;
    char c;
    char buf[8];

    if (dst == NULL)
        *size = 0;
    while (*src != '\0' && len != 0) {
        c = *src;
        if (c >= 0) {
            if (dst == NULL) {
                src++;
                len--;
                (*size)++;
            } else if (pos < *size) {
                *dst = *src;
                src++;
                dst++;
                len--;
                pos++;
            } else {
                return 4;
            }
        } else {
            src++;
            len--;
            if (CSet_UTF8_Encode((unsigned char)c, buf) != 0)
                return 1;
            p = buf;
            while (*p != '\0') {
                if (dst == NULL) {
                    p++;
                    (*size)++;
                } else if (pos < *size) {
                    *dst = *p++;
                    pos++;
                    dst++;
                } else {
                    return 4;
                }
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        *dst = '\0';
    } else {
        return 4;
    }
    return 0;
}

static int PDI_Utf8ToLatin1(const char *src, char *dst, unsigned int *size, char repl)
{
    unsigned int pos = 0;
    unsigned int ucs;
    unsigned char ch;
    char c;

    if (dst == NULL)
        *size = 0;
    while (*src != '\0') {
        c = *src;
        if (c >= 0) {
            if (dst == NULL) {
                (*size)++;
                src++;
            } else if (pos < *size) {
                src++;
                *dst = c;
                dst++;
                pos++;
            } else {
                return 4;
            }
        } else {
            if (CSet_UTF8_Decode(&src, &ucs) != 0)
                return 1;
            if (ucs <= 0xff)
                ch = ucs;
            else
                ch = repl;
            if (dst == NULL) {
                (*size)++;
            } else if (pos < *size) {
                *dst = ch;
                dst++;
                pos++;
            } else {
                return 4;
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        *dst = '\0';
    } else {
        return 4;
    }
    return 0;
}

int iso8859_1_To_utf8(const char *src, int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Latin1ToUtf8(src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int iso8859_1_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Latin1ToUtf8(src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_To_iso8859_1(const char *src, char *dst, unsigned int size, char repl)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToLatin1(src, dst, &size, repl);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_To_iso8859_1_size(const char *src, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToLatin1(src, NULL, size, ' ');
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

static int PDI_GreekToUtf8(const char *src, int len, char *dst, unsigned int *size)
{
    unsigned int pos = 0;
    char *p;
    char c;
    unsigned int u;
    unsigned int code;
    char buf[8];

    if (dst == NULL)
        *size = 0;
    while (*src != '\0' && len != 0) {
        c = *src;
        if (c >= 0) {
            if (dst == NULL) {
                src++;
                len--;
                (*size)++;
            } else if (pos < *size) {
                *dst = *src;
                src++;
                dst++;
                len--;
                pos++;
            } else {
                return 4;
            }
        } else {
            u = (unsigned char)*src;
            src++;
            len--;
            if (u <= 0xa0) {
                code = u;
            } else if (u <= 0xa5) {
                code = (unsigned short)gsm_specials[u - 0xa1];
            } else if (u <= 0xb3) {
                switch ((int)u) {
                case 0xaa:
                    code = 0x37a;
                    break;
                case 0xae:
                    code = 0;
                    break;
                case 0xaf:
                    code = 0x2015;
                    break;
                default:
                    code = u;
                    break;
                }
            } else {
                switch ((int)u) {
                case 0xd2:
                    code = 0;
                    break;
                case 0xb7:
                    code = 0xb7;
                    break;
                case 0xbb:
                    code = 0xbb;
                    break;
                case 0xbd:
                    code = 0xbd;
                    break;
                default:
                    code = u + 0x2d0;
                    break;
                }
            }
            if (code != 0) {
                if (CSet_UTF8_Encode(code, buf) != 0)
                    return 1;
                p = buf;
                while (*p != '\0') {
                    if (dst == NULL) {
                        p++;
                        (*size)++;
                    } else if (pos < *size) {
                        *dst = *p++;
                        pos++;
                        dst++;
                    } else {
                        return 4;
                    }
                }
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        *dst = '\0';
    } else {
        return 4;
    }
    return 0;
}

static int PDI_Utf8ToGreek(const char *src, char *dst, unsigned int *size, unsigned char repl)
{
    unsigned int pos = 0;
    unsigned int ucs;
    unsigned char ch;
    char c;

    if (dst == NULL)
        *size = 0;
    while (*src != '\0') {
        c = *src;
        if (c >= 0) {
            if (dst == NULL) {
                (*size)++;
                src++;
            } else if (pos < *size) {
                src++;
                *dst = c;
                dst++;
                pos++;
            } else {
                return 4;
            }
        } else {
            if (CSet_UTF8_Decode(&src, &ucs) != 0)
                return 1;
            if (ucs <= 0xa0) {
                ch = ucs;
            } else if (ucs <= 0xa5) {
                ch = repl;
            } else if (ucs <= 0xb3) {
                switch (ucs) {
                case 0xaa:
                    ch = repl;
                    break;
                case 0xae:
                    ch = repl;
                    break;
                case 0xaf:
                    ch = repl;
                    break;
                default:
                    ch = ucs;
                    break;
                }
            } else if (ucs <= 0x383) {
                switch (ucs) {
                case 0xb7:
                    ch = 0xb7;
                    break;
                case 0xbb:
                    ch = 0xbb;
                    break;
                case 0xbd:
                    ch = 0xbd;
                    break;
                case 0x37a:
                    ch = 0xaa;
                    break;
                default:
                    ch = repl;
                    break;
                }
            } else if (ucs <= 0x3ce) {
                switch (ucs) {
                case 0x387:
                    ch = 0xb7;
                    break;
                case 0x38b:
                    ch = 0xbb;
                    break;
                case 0x38d:
                    ch = 0xbd;
                    break;
                case 0x3a2:
                    ch = repl;
                    break;
                default:
                    ch = ucs + 0x30;
                    break;
                }
            } else {
                switch (ucs) {
                case 0x2015:
                    ch = 0xaf;
                    break;
                case 0x2018:
                    ch = 0xa1;
                    break;
                case 0x2019:
                    ch = 0xa2;
                    break;
                case 0x20ac:
                    ch = 0xa4;
                    break;
                case 0x20af:
                    ch = 0xa5;
                    break;
                default:
                    ch = repl;
                    break;
                }
            }
            if (dst == NULL) {
                (*size)++;
            } else if (pos < *size) {
                *dst = ch;
                dst++;
                pos++;
            } else {
                return 4;
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        *dst = '\0';
    } else {
        return 4;
    }
    return 0;
}

int iso8859_7_To_utf8(const char *src, int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_GreekToUtf8(src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int iso8859_7_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_GreekToUtf8(src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_To_iso8859_7(const char *src, char *dst, unsigned int size, char repl)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToGreek(src, dst, &size, repl);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_To_iso8859_7_size(const char *src, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToGreek(src, NULL, size, ' ');
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

static int PDI_Latin9ToUtf8(const char *src, int len, char *dst, unsigned int *size)
{
    unsigned int pos = 0;
    char *p;
    char c;
    unsigned int u;
    unsigned int code;
    char buf[8];

    if (dst == NULL)
        *size = 0;
    while (*src != '\0' && len != 0) {
        c = *src;
        if (c >= 0) {
            if (dst == NULL) {
                src++;
                len--;
                (*size)++;
            } else if (pos < *size) {
                *dst = *src;
                src++;
                dst++;
                len--;
                pos++;
            } else {
                return 4;
            }
        } else {
            u = (unsigned char)*src;
            src++;
            if (u == 0xa4)
                code = 0x20ac;
            else if (u == 0xa6)
                code = 0x160;
            else if (u == 0xa8)
                code = 0x161;
            else if (u == 0xb4)
                code = 0x17d;
            else if (u == 0xb8)
                code = 0x17e;
            else if (u == 0xbc)
                code = 0x152;
            else if (u == 0xbd)
                code = 0x153;
            else if (u == 0xbe)
                code = 0x178;
            else
                code = u;
            len--;
            if (CSet_UTF8_Encode(code, buf) != 0)
                return 1;
            p = buf;
            while (*p != '\0') {
                if (dst == NULL) {
                    p++;
                    (*size)++;
                } else if (pos < *size) {
                    *dst = *p++;
                    pos++;
                    dst++;
                } else {
                    return 4;
                }
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        *dst = '\0';
    } else {
        return 4;
    }
    return 0;
}

static int PDI_Utf8ToLatin9(const char *src, char *dst, unsigned int *size, char repl)
{
    unsigned int pos = 0;
    unsigned int ucs;
    unsigned char ch;
    char c;

    if (dst == NULL)
        *size = 0;
    while (*src != '\0') {
        c = *src;
        if (c >= 0) {
            if (dst == NULL) {
                (*size)++;
                src++;
            } else if (pos < *size) {
                src++;
                *dst = c;
                dst++;
                pos++;
            } else {
                return 4;
            }
        } else {
            if (CSet_UTF8_Decode(&src, &ucs) != 0)
                return 1;
            if (ucs <= 0xff)
                ch = ucs;
            else
                ch = repl;
            if (dst == NULL) {
                (*size)++;
            } else if (pos < *size) {
                *dst = ch;
                dst++;
                pos++;
            } else {
                return 4;
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        *dst = '\0';
    } else {
        return 4;
    }
    return 0;
}

int iso8859_15_To_utf8(const char *src, int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Latin9ToUtf8(src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int iso8859_15_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Latin9ToUtf8(src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_To_iso8859_15(const char *src, char *dst, unsigned int size, char repl)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToLatin9(src, dst, &size, repl);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_To_iso8859_15_size(const char *src, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToLatin9(src, NULL, size, ' ');
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

static int PDI_QpDecode(const char *src, int len, char *dst, unsigned int *size)
{
    unsigned char out = 0;
    char hex[3];
    unsigned int pos = 0;
    const char *p;
    int n;
    int err;
    char c;

    if (dst == NULL)
        *size = 0;
    hex[2] = '\0';
    while (*src != '\0' && len != 0) {
        c = *src;
        if (c < 0)
            return 1;
        if (c == '=') {
            p = src + 1;
            n = len - 1;
            err = 0;
            if (*p != '\0' && n != 0) {
                hex[0] = *p;
                p++;
                n--;
                if (*p != '\0' && n != 0) {
                    hex[1] = *p++;
                    n--;
                    err = 1;
                }
            }
            if (!err)
                return 1;
            if (hex[0] == '\r' && hex[1] == '\n') {
                src += 2;
                len -= 2;
                err = 1;
            } else {
                err = hex2bin(hex, &out);
            }
            src++;
            len--;
            if (err != 0)
                continue;
            src = p;
            len = n;
            if (dst == NULL) {
                (*size)++;
            } else if (pos < *size) {
                *dst = out;
                dst++;
                pos++;
            } else {
                return 4;
            }
        } else {
            if (dst == NULL) {
                (*size)++;
                src++;
                len--;
            } else if (pos < *size) {
                *dst = *src;
                src++;
                dst++;
                len--;
                pos++;
            } else {
                return 4;
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        *dst = '\0';
    } else {
        return 4;
    }
    return 0;
}

static int PDI_QpLatin1Decode(const char *src, int len, char *dst, unsigned int *size)
{
    unsigned char out = 0;
    char utf[8];
    char hex[3];
    unsigned int pos = 0;
    const char *p;
    char *u;
    int n;
    int err;
    char c;

    if (dst == NULL)
        *size = 0;
    hex[2] = '\0';
    while (*src != '\0' && len != 0) {
        c = *src;
        if (c < 0)
            return 1;
        if (c == '=') {
            p = src + 1;
            n = len - 1;
            err = 0;
            if (*p != '\0' && n != 0) {
                hex[0] = *p;
                p++;
                n--;
                if (*p != '\0' && n != 0) {
                    hex[1] = *p++;
                    n--;
                    err = 1;
                }
            }
            if (!err)
                return 1;
            if (hex[0] == '\r' && hex[1] == '\n') {
                src += 2;
                len -= 2;
                err = 1;
            } else {
                err = hex2bin(hex, &out);
            }
            src++;
            len--;
            if (err != 0)
                continue;
            src = p;
            len = n;
            u = utf;
            if (CSet_UTF8_Encode(out, u) != 0)
                return 1;
            while (*u != '\0') {
                if (dst == NULL) {
                    u++;
                    (*size)++;
                } else if (pos < *size) {
                    *dst = *u;
                    u++;
                    pos++;
                    dst++;
                } else {
                    return 4;
                }
            }
        } else {
            if (dst == NULL) {
                src++;
                len--;
                (*size)++;
            } else if (pos < *size) {
                *dst = *src;
                pos++;
                src++;
                dst++;
                len--;
            } else {
                return 4;
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        *dst = '\0';
    } else {
        return 4;
    }
    return 0;
}

static int PDI_QpLatin9Decode(const char *src, int len, char *dst, unsigned int *size)
{
    unsigned char out = 0;
    char utf[8];
    char hex[3];
    unsigned int pos = 0;
    unsigned int u;
    unsigned int code;
    const char *p;
    char *b;
    int n;
    int err;
    char c;

    if (dst == NULL)
        *size = 0;
    hex[2] = '\0';
    while (*src != '\0' && len != 0) {
        c = *src;
        if (c < 0)
            return 1;
        if (c == '=') {
            p = src + 1;
            n = len - 1;
            err = 0;
            if (*p != '\0' && n != 0) {
                hex[0] = *p;
                p++;
                n--;
                if (*p != '\0' && n != 0) {
                    hex[1] = *p++;
                    n--;
                    err = 1;
                }
            }
            if (!err)
                return 1;
            if (hex[0] == '\r' && hex[1] == '\n') {
                src += 2;
                len -= 2;
                err = 1;
            } else {
                err = hex2bin(hex, &out);
            }
            src++;
            len--;
            if (err != 0)
                continue;
            src = p;
            len = n;
            u = out;
            if (u == 0xa4)
                code = 0x20ac;
            else if (u == 0xa6)
                code = 0x160;
            else if (u == 0xa8)
                code = 0x161;
            else if (u == 0xb4)
                code = 0x17d;
            else if (u == 0xb8)
                code = 0x17e;
            else if (u == 0xbc)
                code = 0x152;
            else if (u == 0xbd)
                code = 0x153;
            else if (u == 0xbe)
                code = 0x178;
            else
                code = u;
            b = utf;
            if (CSet_UTF8_Encode(code, b) != 0)
                return 1;
            while (*b != '\0') {
                if (dst == NULL) {
                    b++;
                    (*size)++;
                } else if (pos < *size) {
                    *dst = *b;
                    b++;
                    pos++;
                    dst++;
                } else {
                    return 4;
                }
            }
        } else {
            if (dst == NULL) {
                src++;
                len--;
                (*size)++;
            } else if (pos < *size) {
                *dst = *src;
                pos++;
                src++;
                dst++;
                len--;
            } else {
                return 4;
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        *dst = '\0';
    } else {
        return 4;
    }
    return 0;
}

int iso8859_1_quotedPrintable_To_utf8(const char *src, int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_QpLatin1Decode(src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int iso8859_1_quotedPrintable_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_QpLatin1Decode(src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int iso8859_15_quotedPrintable_To_utf8(const char *src, int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_QpLatin9Decode(src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int iso8859_15_quotedPrintable_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_QpLatin9Decode(src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_quotedPrintable_To_utf8(const char *src, int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_QpDecode(src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_quotedPrintable_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_QpDecode(src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

static __inline__ int PDI_QpSjisDecode(const char *src, int len, char *dst, unsigned int *size)
{
    unsigned char out = 0;
    char hex[3];
    int pos = 0;
    char *buf;
    const char *p;
    int n;
    int err;
    char c;

    if (src == NULL)
        return 3;
    if (len < 0)
        return 2;
    if (dst == NULL) {
        *size = 0;
        return 0;
    }
    buf = internStarRec_PAL_calloc(len + 1, 1);
    if (buf == NULL)
        return 1;
    hex[2] = '\0';
    while (*src != '\0' && len != 0) {
        c = *src;
        if (c == '=') {
            p = src + 1;
            n = len - 1;
            err = 0;
            if (*p != '\0' && n != 0) {
                hex[0] = *p;
                p++;
                n--;
                if (*p != '\0' && n != 0) {
                    hex[1] = *p++;
                    n--;
                    err = 1;
                }
            }
            if (err) {
                if (hex[0] == '\r' && hex[1] == '\n') {
                    src += 2;
                    len -= 2;
                    err = 1;
                } else {
                    err = hex2bin(hex, &out);
                }
            } else {
                return 1;
            }
            src++;
            len--;
            if (err != 0)
                continue;
            src = p;
            len = n;
            buf[pos] = out;
            pos++;
        } else {
            buf[pos++] = *src++;
            len--;
        }
    }
    if (shiftJIS_To_utf8(buf, pos, dst, *size) != 0)
        return 1;
    if (buf != NULL)
        internStarRec_PAL_free(buf);
    return 0;
}

int shift_jis_quotedPrintable_To_utf8(const char *src, int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_QpSjisDecode(src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

static int PDI_SjisToUtf8(const unsigned char *src, unsigned int len, char *dst, unsigned int *size)
{
    unsigned int pos = 0;
    unsigned int ucs = 0;
    const unsigned char *s;
    const unsigned char *q;
    unsigned int i;
    unsigned char c;
    unsigned int code;
    int found;
    int lo;
    int hi;
    struct sjis_pair *p;
    struct sjis_pair *e;
    char buf[8];
    int k;
    char *d;
    int ret;

    ret = 3;
    if (src != NULL) if (size != NULL) {
        if (dst == NULL)
            *size = 0;
        for (i = 0; i < len; i++) {
            s = src + i;
            q = s + 1;
            c = *s;
            if (c < 0x20) {
                ucs = c;
                found = 1;
            } else if ((unsigned char)(*s - 0x20) < 0x60) {
                ucs = c;
                found = 1;
                if (c == 0x5c)
                    ucs = 0xa5;
                else if (c == 0x7e)
                    ucs = 0x203e;
            } else if ((unsigned char)(*s + 0x5f) < 0x3f) {
                ucs = c + 0xfec0;
                found = 1;
            } else if ((unsigned char)(c + 0x7f) < 0x1f || (unsigned char)(c + 0x20) < 0x1d) {
                code = (unsigned short)((c << 8) + *q);
                switch (c) {
                    case 0x81:
                        lo = 0;
                        hi = 146;
                        break;
                    case 0x82:
                        lo = 152;
                        hi = 296;
                        break;
                    case 0x83:
                        lo = 304;
                        hi = 437;
                        break;
                    case 0x84:
                        lo = 440;
                        hi = 537;
                        break;
                    case 0x87:
                        lo = 544;
                        hi = 626;
                        break;
                    case 0x88:
                        lo = 632;
                        hi = 725;
                        break;
                    case 0x89:
                        lo = 728;
                        hi = 915;
                        break;
                    case 0x8a:
                        lo = 920;
                        hi = 1107;
                        break;
                    case 0x8b:
                        lo = 1112;
                        hi = 1299;
                        break;
                    case 0x8c:
                        lo = 1304;
                        hi = 1491;
                        break;
                    case 0x8d:
                        lo = 1496;
                        hi = 1683;
                        break;
                    case 0x8e:
                        lo = 1688;
                        hi = 1875;
                        break;
                    case 0x8f:
                        lo = 1880;
                        hi = 2067;
                        break;
                    case 0x90:
                        lo = 2072;
                        hi = 2259;
                        break;
                    case 0x91:
                        lo = 2264;
                        hi = 2451;
                        break;
                    case 0x92:
                        lo = 2456;
                        hi = 2643;
                        break;
                    case 0x93:
                        lo = 2648;
                        hi = 2835;
                        break;
                    case 0x94:
                        lo = 2840;
                        hi = 3027;
                        break;
                    case 0x95:
                        lo = 3032;
                        hi = 3219;
                        break;
                    case 0x96:
                        lo = 3224;
                        hi = 3411;
                        break;
                    case 0x97:
                        lo = 3416;
                        hi = 3603;
                        break;
                    case 0x98:
                        lo = 3608;
                        hi = 3752;
                        break;
                    case 0x99:
                        lo = 3760;
                        hi = 3947;
                        break;
                    case 0x9a:
                        lo = 3952;
                        hi = 4139;
                        break;
                    case 0x9b:
                        lo = 4144;
                        hi = 4331;
                        break;
                    case 0x9c:
                        lo = 4336;
                        hi = 4523;
                        break;
                    case 0x9d:
                        lo = 4528;
                        hi = 4715;
                        break;
                    case 0x9e:
                        lo = 4720;
                        hi = 4907;
                        break;
                    case 0x9f:
                        lo = 4912;
                        hi = 5099;
                        break;
                    case 0xe0:
                        lo = 5104;
                        hi = 5291;
                        break;
                    case 0xe1:
                        lo = 5296;
                        hi = 5483;
                        break;
                    case 0xe2:
                        lo = 5488;
                        hi = 5675;
                        break;
                    case 0xe3:
                        lo = 5680;
                        hi = 5867;
                        break;
                    case 0xe4:
                        lo = 5872;
                        hi = 6059;
                        break;
                    case 0xe5:
                        lo = 6064;
                        hi = 6251;
                        break;
                    case 0xe6:
                        lo = 6256;
                        hi = 6443;
                        break;
                    case 0xe7:
                        lo = 6448;
                        hi = 6635;
                        break;
                    case 0xe8:
                        lo = 6640;
                        hi = 6827;
                        break;
                    case 0xe9:
                        lo = 6832;
                        hi = 7019;
                        break;
                    case 0xea:
                        lo = 7024;
                        hi = 7123;
                        break;
                    case 0xed:
                        lo = 7128;
                        hi = 7315;
                        break;
                    case 0xee:
                        lo = 7320;
                        hi = 7505;
                        break;
                    case 0xfa:
                        lo = 7512;
                        hi = 7699;
                        break;
                    case 0xfb:
                        lo = 7704;
                        hi = 7891;
                        break;
                    case 0xfc:
                        lo = 7896;
                        hi = 7907;
                        break;
                    default:
                        lo = 0;
                        hi = 0;
                        break;
                }
                found = 0;
                p = &sjis_by_code[lo];
                e = &sjis_by_code[hi];
                for (; p <= e; p++) {
                    if (p->code == code) {
                        found = 1;
                        ucs = p->ucs;
                        break;
                    }
                }
                if (!found)
                    ucs = 0x20;
                if (*s == 0x81) {
                    if (code == 0x815c)
                        ucs = 0x2014;
                    else if (code == 0x815f)
                        ucs = 0x5c;
                    else if (code == 0x8160)
                        ucs = 0x301c;
                    else if (code == 0x8161)
                        ucs = 0x2016;
                }
                if (i + 1 < len)
                    i++;
            } else {
                return 1;
            }
            if (found == 1) {
                if (CSet_UTF8_Encode(ucs, buf) != 0)
                    return 1;
                if (buf[0] != '\0') {
                    d = (char *)(pos + (unsigned int)dst);
                    k = 0;
                    do {
                        if (dst == NULL) {
                            k++;
                            (*size)++;
                        } else if (pos < *size) {
                            *d++ = buf[k++];
                            pos++;
                        } else {
                            *d = '\0';
                            return 4;
                        }
                    } while (buf[k] != '\0');
                }
            }
        }
        if (dst == NULL) {
            (*size)++;
        } else if (pos < *size) {
            dst[pos] = '\0';
        } else {
            return 4;
        }
        ret = 0;
    }
    return ret;
}

static int PDI_Utf8ToSjis(const char *src, char *dst, unsigned int *size, char repl)
{
    char *d = dst;
    unsigned int code;
    unsigned int pos = 0;
    const char *s = src;
    unsigned int count;
    unsigned int n = 0;
    int hi = 0;
    int found = 0;
    unsigned short sjis = 0;
    int lo = 0;
    int ret = 3;
    unsigned char h;
    struct sjis_pair *p;
    struct sjis_pair *e;

    if (src != NULL) if (size != NULL) {
        if (d == NULL)
            *size = 0;
        count = StarRec_UTF8_strlen(src);
        while (n < count) {
            if (CSet_UTF8_Decode(&s, &code) != 0)
                return 1;
            n++;
            h = code >> 8;
            if (code < 0x80) {
                sjis = code;
            } else if (code - 0xff61 < 0x3f) {
                sjis = code - 0xfec0;
            } else {
                if (h <= 0x20) {
                    lo = 0;
                    hi = 135;
                } else if (h >= 0x26 && h <= 0x32) {
                    lo = 299;
                    hi = 514;
                } else if (h > 0xfa) {
                    lo = 7619;
                    hi = 7723;
                } else if (h >= 0x21 && h <= 0x25) {
                    lo = 136;
                    hi = 298;
                } else if (h >= 0x33 && h <= 0x4e) {
                    lo = 515;
                    hi = 663;
                } else if (h >= 0x4f && h <= 0x50) {
                    lo = 664;
                    hi = 872;
                } else if (h >= 0x51 && h <= 0x52) {
                    lo = 873;
                    hi = 1114;
                } else if (h >= 0x53 && h <= 0x54) {
                    lo = 1115;
                    hi = 1339;
                } else if (h >= 0x55 && h <= 0x57) {
                    lo = 1340;
                    hi = 1545;
                } else if (h >= 0x58 && h <= 0x5a) {
                    lo = 1546;
                    hi = 1780;
                } else if (h >= 0x5b && h <= 0x5c) {
                    lo = 1781;
                    hi = 1988;
                } else if (h >= 0x5d && h <= 0x5e) {
                    lo = 1989;
                    hi = 2170;
                } else if (h >= 0x5f && h <= 0x60) {
                    lo = 2171;
                    hi = 2404;
                } else if (h >= 0x61 && h <= 0x62) {
                    lo = 2405;
                    hi = 2625;
                } else if (h >= 0x63 && h <= 0x65) {
                    lo = 2626;
                    hi = 2876;
                } else if (h >= 0x66 && h <= 0x67) {
                    lo = 2877;
                    hi = 3124;
                } else if (h >= 0x68 && h <= 0x69) {
                    lo = 3125;
                    hi = 3324;
                } else if (h >= 0x6a && h <= 0x6c) {
                    lo = 3325;
                    hi = 3586;
                } else if (h >= 0x6d && h <= 0x6f) {
                    lo = 3587;
                    hi = 3854;
                } else if (h >= 0x70 && h <= 0x73) {
                    lo = 3855;
                    hi = 4139;
                } else if (h >= 0x74 && h <= 0x75) {
                    lo = 4140;
                    hi = 4325;
                } else if (h >= 0x76 && h <= 0x77) {
                    lo = 4326;
                    hi = 4485;
                } else if (h >= 0x78 && h <= 0x7a) {
                    lo = 4486;
                    hi = 4729;
                } else if (h >= 0x7b && h <= 0x7d) {
                    lo = 4730;
                    hi = 5016;
                } else if (h >= 0x7e && h <= 0x81) {
                    lo = 5017;
                    hi = 5329;
                } else if (h >= 0x82 && h <= 0x83) {
                    lo = 5330;
                    hi = 5505;
                } else if (h >= 0x84 && h <= 0x86) {
                    lo = 5506;
                    hi = 5728;
                } else if (h >= 0x87 && h <= 0x8a) {
                    lo = 5729;
                    hi = 6069;
                } else if (h >= 0x8b && h <= 0x8e) {
                    lo = 6070;
                    hi = 6338;
                } else if (h >= 0x8f && h <= 0x91) {
                    lo = 6339;
                    hi = 6615;
                } else if (h >= 0x92 && h <= 0x95) {
                    lo = 6616;
                    hi = 6877;
                } else if (h >= 0x96 && h <= 0x98) {
                    lo = 6878;
                    hi = 7140;
                } else if (h >= 0x99 && h <= 0x9c) {
                    lo = 7141;
                    hi = 7389;
                } else if (h >= 0x9d && h <= 0xfa) {
                    lo = 7390;
                    hi = 7618;
                }
                p = &sjis_by_ucs[lo];
                e = &sjis_by_ucs[hi];
                for (; p <= e; p++) {
                    if (code == p->ucs) {
                        sjis = p->code;
                        found = 1;
                        break;
                    }
                }
                if (!found)
                    sjis = repl;
            }
            if (sjis < 0x80 || (unsigned short)(sjis - 0xa1) < 0x3f) {
                if (d == NULL) {
                    (*size)++;
                } else if (pos < *size) {
                    *d = sjis;
                    pos++;
                    d++;
                } else {
                    return 4;
                }
            } else {
                if (d == NULL) {
                    (*size)++;
                } else if (pos < *size) {
                    *d = sjis >> 8;
                    d++;
                    *d = sjis;
                    pos += 2;
                    d++;
                } else {
                    return 4;
                }
            }
        }
        if (d == NULL) {
            (*size)++;
        } else if (pos < *size) {
            *d = '\0';
        } else {
            return 4;
        }
        ret = 0;
    }
    return ret;
}

int shiftJIS_To_utf8(const char *src, int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_SjisToUtf8((const unsigned char *)src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int shiftJIS_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_SjisToUtf8((const unsigned char *)src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_To_shiftJIS(const char *src, char *dst, unsigned int size, char repl)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToSjis(src, dst, &size, repl);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int utf8_To_shiftJIS_size(const char *src, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToSjis(src, NULL, size, ' ');
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

static int PDI_Utf8ToUcs2(const char *src, char *dst, unsigned int *size)
{
    unsigned int pos = 0;
    unsigned int code;

    if (dst == NULL)
        *size = 0;
    while (*src != '\0') {
        if (CSet_UTF8_Decode(&src, &code) != 0)
            return 1;
        if (code > 0xffff)
            code = 0xfffd;
        if (dst == NULL) {
            *size += 2;
        } else if (pos < *size) {
            dst[pos++] = code >> 8;
            if (pos < *size)
                dst[pos++] = code;
            else
                return 4;
        } else {
            return 4;
        }
    }
    return 0;
}

static int PDI_Utf8ToUcs2Hex(const char *src, char *dst, unsigned int *size)
{
    unsigned int pos = 0;
    unsigned int code;
    unsigned int mask;
    unsigned int nib;
    int shift;

    if (dst == NULL)
        *size = 0;
    while (*src != '\0') {
        if (CSet_UTF8_Decode(&src, &code) != 0)
            return 1;
        if (code > 0xffff)
            code = 0xfffd;
        if (dst == NULL) {
            *size += 4;
            continue;
        }
        for (shift = 12, mask = 0xf000; mask != 0; mask >>= 4) {
            nib = (code >> shift) & 0xf;
            if (shift != 0)
                shift -= 4;
            if (pos < *size) {
                if (nib <= 9)
                    nib += '0';
                else
                    nib += '7';
                dst[pos++] = nib;
            } else {
                return 4;
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        dst[pos] = '\0';
    } else {
        return 4;
    }
    return 0;
}

static int PDI_Ucs2ToUtf8(const char *src, unsigned int len, char *dst, unsigned int *size)
{
    char buf[8];
    unsigned int pos = 0;
    unsigned int i;
    char *b;

    if (dst == NULL)
        *size = 0;
    if (len & 1)
        return 1;
    for (i = 0; i < len; i += 2) {
        if (CSet_UTF8_Encode(((src[i] << 8) & 0xff00) | (unsigned char)src[i + 1], buf) != 0)
            return 1;
        b = buf;
        while (*b != '\0') {
            if (dst == NULL) {
                b++;
                (*size)++;
            } else if (pos < *size) {
                dst[pos++] = *b++;
            } else {
                return 4;
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        dst[pos] = '\0';
    } else {
        return 4;
    }
    return 0;
}

static int PDI_Ucs2HexToUtf8(const char *src, int len, char *dst, unsigned int *size)
{
    char buf[8];
    unsigned int code = 0;
    int shift = 12;
    unsigned int mask = 0xf000;
    unsigned int pos = 0;
    unsigned char c;
    char *b;

    if (dst == NULL)
        *size = 0;
    while (*src != '\0' && len != 0) {
        c = *src;
        src++;
        len--;
        if (c > 'z')
            return 1;
        if (c > 0x60)
            c -= 87;
        else if (c > 'Z')
            return 1;
        else if (c > 0x40)
            c -= 55;
        else if (c > '9')
            return 1;
        else if (c > 0x29)
            c -= 48;
        else
            return 1;
        code |= (c << shift) & mask;
        if (shift == 0) {
            if (CSet_UTF8_Encode(code, buf) != 0)
                return 1;
            b = buf;
            while (*b != '\0') {
                if (dst == NULL) {
                    b++;
                    (*size)++;
                } else if (pos < *size) {
                    dst[pos++] = *b++;
                } else {
                    return 4;
                }
            }
            code = 0;
            shift = 12;
            mask = 0xf000;
        } else {
            mask >>= 4;
            shift -= 4;
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        dst[pos] = '\0';
    } else {
        return 4;
    }
    return 0;
}

int CSet_UTF8_To_UCS2(const char *src, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToUcs2(src, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int CSet_UTF8_To_UCS2_size(const char *src, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToUcs2(src, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int CSet_UTF8_To_UCS2hex(const char *src, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToUcs2Hex(src, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int CSet_UTF8_To_UCS2hex_size(const char *src, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToUcs2Hex(src, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int CSet_UCS2_To_UTF8(const char *src, int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Ucs2ToUtf8(src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int CSet_UCS2_To_UTF8_size(const char *src, int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Ucs2ToUtf8(src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int CSet_UCS2hex_To_UTF8(const char *src, int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Ucs2HexToUtf8(src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int CSet_UCS2hex_To_UTF8_size(const char *src, int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Ucs2HexToUtf8(src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

static int PDI_Utf8ToUtf16(const char *src, char *dst, unsigned int *size)
{
    unsigned int pos = 0;
    unsigned int code;
    unsigned short high;
    unsigned short unit;

    if (dst == NULL)
        *size = 0;
    while (*src != '\0') {
        if (CSet_UTF8_Decode(&src, &code) != 0)
            return 1;
        unit = code;
        if (code & 0x1f0000) {
            unsigned int h1 = ((((code & 0x1f0000) >> 16) - 1) & 0xf) * 0x40;
            unsigned int h2 = (code >> 10) & 0x3f;
            unsigned int lo = code & 0x3ff;
            high = h1 + h2 + 0xd800;
            unit = lo + 0xdc00;
            if (dst == NULL) {
                *size += 2;
            } else if (pos < *size) {
                dst[pos++] = high >> 8;
                if (pos < *size)
                    dst[pos++] = high;
                else
                    return 4;
            } else {
                return 4;
            }
        }
        if (dst == NULL) {
            *size += 2;
        } else if (pos < *size) {
            dst[pos++] = unit >> 8;
            if (pos < *size)
                dst[pos++] = unit;
            else
                return 4;
        } else {
            return 4;
        }
    }
    return 0;
}

static int PDI_Utf16ToUtf8(const char *src, int len, char *dst, unsigned int *size)
{
    char buf[8];
    unsigned int pos = 0;
    unsigned int code;
    int i;
    char c;
    union { signed char s; unsigned char u; } c2;
    char *b;

    if (dst == NULL)
        *size = 0;
    if (len & 1)
        return 1;
    for (i = 0; i < len; i += 2) {
        c = *src;
        if ((c & 0xfc) != 0xd8) {
            src++;
            code = ((unsigned char)c << 8) + (unsigned char)*src++;
        } else {
            i += 2;
            if (i >= len)
                goto full;
            src++;
            code = (c << 2) & 0xc;
            c2.s = *src++;
            {
                unsigned int t1 = (((code | ((c2.s >> 6) & 3)) + 1) << 16);
                unsigned int t2 = (c2.u & 0x3f) << 10;
                unsigned int t3 = *src++;
                t3 &= 3;
                t3 <<= 8;
                code = t1 | t2 | t3;
                t3 = (unsigned char)*src++;
                code |= t3;
            }
        }
        if (CSet_UTF8_Encode(code, buf) != 0)
            return 1;
        b = buf;
        while (*b != '\0') {
            if (dst == NULL) {
                b++;
                (*size)++;
            } else if (pos < *size) {
                dst[pos++] = *b++;
            } else {
full:
                return 4;
            }
        }
    }
    if (dst == NULL) {
        (*size)++;
    } else if (pos < *size) {
        dst[pos] = '\0';
    } else {
        return 4;
    }
    return 0;
}

int UTF8_To_UTF16(const char *src, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToUtf16(src, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int UTF8_To_UTF16_size(const char *src, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf8ToUtf16(src, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int UTF16_To_UTF8(const char *src, int len, char *dst, unsigned int size)
{
    int ret;
    int err;

    if (src == NULL || dst == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf16ToUtf8(src, len, dst, &size);
        if (err != 0) {
            *dst = '\0';
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}

int UTF16_To_UTF8_size(const char *src, int len, unsigned int *size)
{
    int ret;
    int err;

    if (src == NULL || size == NULL) {
        ret = 3;
    } else {
        err = PDI_Utf16ToUtf8(src, len, NULL, size);
        if (err != 0) {
            *size = 0;
            ret = err;
        } else {
            ret = 0;
        }
    }
    return ret;
}
