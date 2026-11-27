#include "pdi.h"

int PDI_Utf8Decode(const char **pos, unsigned int *code);

int PDI_Utf8Length(const char *text)
{
    int count = 0;
    const char *pos = text;
    unsigned int code;

    if (text == NULL)
        return 0;
    while (*pos != '\0') {
        if (PDI_Utf8Decode(&pos, &code) != 0)
            return 0;
        count++;
    }
    return count;
}

int PDI_StrSize(const char *text)
{
    int len = 0;

    if (text == NULL)
        return 0;
    while (*text != '\0') {
        len++;
        text++;
    }
    return len + 1;
}

char *PDI_Utf8CopyChars(char *dst, const char *src, unsigned int chars)
{
    unsigned int count = 0;
    const char *next;
    unsigned int code;

    if (dst == NULL || src == NULL)
        return dst;
    while (*src != '\0' && count < chars) {
        next = src;
        if (PDI_Utf8Decode(&next, &code) != 0)
            break;
        while (src != next)
            *dst++ = *src++;
        count++;
    }
    *dst = '\0';
    return dst;
}

int PDI_Utf8CharsInBytes(const char *text, unsigned int bytes)
{
    int count = 0;
    unsigned int total = 0;

    if (text == NULL)
        return 0;
    while (*text != '\0') {
        unsigned char c = *text;
        int len = 1;
        if ((signed char)c < 0) {
            len = 2;
            if (c > 0xdf) {
                len = 3;
                if (c > 0xef)
                    len = 4;
            }
        }
        total += len;
        text += len;
        if (total >= bytes) {
            if (total > bytes)
                return count;
            return count + 1;
        }
        count++;
    }
    return count;
}

char *PDI_Utf8CopyBytes(char *dst, const char *src, int size)
{
    int chars;

    if (dst == NULL || src == NULL)
        return NULL;
    chars = PDI_Utf8CharsInBytes(src, size - 1);
    if (chars == 0) {
        *dst = '\0';
        return dst;
    }
    PDI_Utf8CopyChars(dst, src, chars);
    return dst;
}

int PDI_Utf8BytesOfChars(const char *text, unsigned int chars)
{
    unsigned int count = 0;
    int bytes = 0;
    const char *pos = text;
    const char *prev;
    unsigned int code;

    if (text == NULL)
        return 0;
    while (*pos != '\0' && count < chars) {
        prev = pos;
        if (PDI_Utf8Decode(&pos, &code) != 0)
            return 0;
        count++;
        bytes += pos - prev;
    }
    return bytes;
}

char *PDI_Utf8CatChars(char *dst, const char *src, unsigned int chars)
{
    return StarRec_PAL_strncat(dst, src, PDI_Utf8BytesOfChars(src, chars));
}

int PDI_Utf8CompareChars(const char *a, const char *b, unsigned int chars)
{
    int la = PDI_Utf8BytesOfChars(a, chars);
    int lb = PDI_Utf8BytesOfChars(b, chars);
    int ret = StarRec_PAL_strncmp(a, b, lb < la ? la : lb);

    if (ret != 0)
        ret = ret > 0 ? 1 : -1;
    return ret;
}

int PDI_Utf8CompareBytes(const char *a, const char *b, unsigned int bytes)
{
    int ca = PDI_Utf8CharsInBytes(a, bytes);
    int cb = PDI_Utf8CharsInBytes(b, bytes);
    int la = PDI_Utf8BytesOfChars(a, ca);
    int lb = PDI_Utf8BytesOfChars(b, cb);
    int ret = StarRec_PAL_strncmp(a, b, lb < la ? la : lb);

    if (ret != 0)
        ret = ret > 0 ? 1 : -1;
    return ret;
}

int PDI_Utf8IsValid(const char *text)
{
    int follow = 0;
    int ok = 1;

    if (text == NULL)
        return 0;
    while (*text != '\0') {
        unsigned char c = *text;
        if (follow == 0) {
            if ((signed char)c >= 0)
                follow = 1;
            else if ((c & 0xe0) == 0xc0)
                follow = 2;
            else if ((c & 0xf0) == 0xe0)
                follow = 3;
            else if ((c & 0xf8) == 0xf0)
                follow = 4;
            else
                return 0;
        } else if ((c & 0xc0) != 0x80) {
            return 0;
        }
        text++;
        follow--;
    }
    if (follow != 0)
        ok = 0;
    return ok;
}

int PDI_Utf8Decode(const char **pos, unsigned int *code)
{
    unsigned int mask;
    int len;
    unsigned char c;

    *code = 0;
    if (*pos == NULL)
        return 3;
    c = **pos;
    mask = 0x7f;
    len = 1;
    if ((signed char)c < 0) {
        mask = 0x1f;
        len = 2;
        if (c > 0xdf) {
            mask = 0x0f;
            len = 3;
            if (c > 0xef) {
                mask = 0x07;
                len = 4;
            }
        }
    }
    while (len-- != 0) {
        *code <<= 6;
        *code += mask & *(*pos)++;
        mask = 0x3f;
    }
    return 0;
}

int PDI_Utf8Encode(unsigned int code, char *out)
{
    int shift;
    unsigned char lead;
    unsigned char mask = 0xff;

    if (out == NULL)
        return 3;
    lead = 0;
    shift = 0;
    if (code > 0x7f) {
        lead = 0xc0;
        shift = 6;
        if (code > 0x7ff) {
            lead = 0xe0;
            shift = 12;
            if (code > 0xffff) {
                lead = 0xf0;
                shift = 18;
                if (code > 0x1fffff)
                    return 1;
            }
        }
    }
    for (; shift >= 0; shift -= 6) {
        if (out != NULL)
            *out++ = lead | (mask & (code >> shift));
        lead = 0x80;
        mask = 0x3f;
    }
    *out = '\0';
    return 0;
}

int PDI_HexDecode(const char *src, int len, unsigned char *dst, unsigned int size)
{
    unsigned int *psize = &size;
    unsigned int pos = 0;
    int err;
    unsigned char hi, lo;

    if (src == NULL || dst == NULL)
        return 3;
    if (dst == NULL)
        size = 0;
    while (*src != '\0' && len != 0) {
        unsigned char c = *src++;
        len--;
        switch (c) {
        case 'a' ... 'z':
            hi = c - 'a' + 10;
            break;
        case 'A' ... 'Z':
            hi = c - 'A' + 10;
            break;
        case '*' ... '9':
            hi = c - '0';
            break;
        default:
            err = 1;
            goto out;
        }
        if (src == NULL) {
            err = 4;
            goto out;
        }
        c = *src++;
        switch (c) {
        case 'a' ... 'z':
            lo = c - 'a' + 10;
            break;
        case 'A' ... 'Z':
            lo = c - 'A' + 10;
            break;
        case '*' ... '9':
            lo = c - '0';
            break;
        default:
            err = 1;
            goto out;
        }
        if (dst == NULL) {
            (*psize)++;
        } else {
            if (pos >= *psize) {
                err = 4;
                goto out;
            }
            dst[pos++] = hi << 4 | lo;
        }
    }
    if (dst == NULL) {
        (*psize)++;
    } else {
        if (pos >= *psize) {
            err = 4;
            goto out;
        }
        dst[pos] = '\0';
    }
    err = 0;
out:
    if (err != 0) {
        *dst = '\0';
        return err;
    }
    return 0;
}

int PDI_HexEncode(const unsigned char *src, char *dst, unsigned int size)
{
    unsigned int *psize = &size;
    unsigned int pos = 0;
    int err;

    if (src == NULL || dst == NULL)
        return 3;
    err = 3;
    if (src != NULL) {
        if (dst == NULL)
            size = 0;
        while (*src != 0) {
            if (dst == NULL) {
                *psize += 2;
            } else {
                unsigned char c = *src++;
                unsigned char hi = (c & 0xf0) >> 4;
                unsigned char lo = c & 0x0f;
                dst[pos++] = hi > 9 ? hi + 55 : hi + 48;
                dst[pos++] = lo > 9 ? lo + 55 : lo + 48;
            }
        }
        if (dst == NULL) {
            (*psize)++;
        } else {
            if (pos >= *psize) {
                err = 4;
                goto out;
            }
            dst[pos] = '\0';
        }
        err = 0;
    }
out:
    if (err != 0) {
        *dst = '\0';
        return err;
    }
    return 0;
}

int PDI_TraceNull(void *ctx, int len, int a, int b, int c, int d, const char *data)
{
    int ret = 0;

    if (data == NULL)
        ret = 2;
    return ret;
}

int PDI_TraceFile(void *ctx, int len, int a, int b, int c, int d, const char *data)
{
    PalFile *file = NULL;
    int ret = 0;

    if (data == NULL)
        ret = 2;
    else if (len == 0)
        ret = 2;
    else if ((file = StarRec_PAL_fopen("./trace_file.txt", "a+")) == NULL)
        ret = 2;
    else if (len != StarRec_PAL_fwrite(data, 1, len, file) || 2 != StarRec_PAL_fwrite("\r\n", 1, 2, file))
        ret = 3;
    if (file != NULL)
        StarRec_PAL_fclose(file);
    return ret;
}
