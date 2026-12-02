#include "../libpdiparser/pdi.h"

int CSet_UTF8_Decode(const char **pos, unsigned int *code);
char *StarRec_PAL_strcat(char *dst, const char *src);
int StarRec_PAL_DllCreateName(const char *name, char *buf, unsigned int *size);
int StarRec_PAL_DllOpen(void ***handle, const char *name);
int StarRec_PAL_DllSym(void **h, const char *sym, void **out);

int StarRec_UTF8_strlen(const char *text)
{
    int count = 0;
    unsigned int code;

    if (text == NULL)
        return 0;
    while (*text != '\0') {
        if (CSet_UTF8_Decode(&text, &code) != 0)
            return 0;
        count++;
    }
    return count;
}

int StarRec_UTF8_strsize(const char *text)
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

char *StarRec_UTF8_strncpy(char *dst, const char *src, unsigned int chars)
{
    unsigned int count = 0;
    const char *next;
    unsigned int code;

    if (dst == NULL || src == NULL)
        return dst;
    while (*src != '\0' && count < chars) {
        next = src;
        if (CSet_UTF8_Decode(&next, &code) != 0)
            break;
        while (src != next)
            *dst++ = *src++;
        count++;
    }
    *dst = '\0';
    return dst;
}

int StarRec_UTF8_strnlen(const char *text, unsigned int bytes)
{
    int count = 0;
    unsigned int total = 0;

    if (text == NULL)
        return 0;
    while (*text != '\0') {
        unsigned char c = *text;
        int len = ((signed char)c >= 0) ? 1 : (c <= 0xdf ? 2 : (c <= 0xef ? 3 : 4));
        total += len;
        if (total >= bytes) {
            if (total > bytes)
                return count;
            return count + 1;
        }
        text += len;
        count++;
    }
    return count;
}

char *StarRec_UTF8_strsizecpy(char *dst, const char *src, int size)
{
    int chars;

    if (dst == NULL || src == NULL)
        return NULL;
    chars = StarRec_UTF8_strnlen(src, size - 1);
    if (chars == 0) {
        *dst = '\0';
        return dst;
    }
    StarRec_UTF8_strncpy(dst, src, chars);
    return dst;
}

int StarRec_UTF8_strnsize(const char *text, unsigned int chars)
{
    unsigned int count = 0;
    int bytes = 0;
    const char *prev;
    unsigned int code;

    if (text == NULL)
        return 0;
    {
        unsigned int limit = chars;
        while (*text != '\0' && count < limit) {
            prev = text;
            if (CSet_UTF8_Decode(&text, &code) != 0)
                return 0;
            count++;
            bytes += text - prev;
        }
    }
    return bytes;
}

char *StarRec_UTF8_strncat(char *dst, const char *src, unsigned int chars)
{
    return StarRec_PAL_strncat(dst, src, StarRec_UTF8_strnsize(src, chars));
}

int StarRec_UTF8_strncmp(const char *a, const char *b, unsigned int chars)
{
    int la = StarRec_UTF8_strnsize(a, chars);
    int lb = StarRec_UTF8_strnsize(b, chars);
    int ret = StarRec_PAL_strncmp(a, b, lb < la ? la : lb);

    if (ret != 0)
        ret = ret > 0 ? 1 : -1;
    return ret;
}

int StarRec_UTF8_strsizecmp(const char *a, const char *b, unsigned int bytes)
{
    int ca = StarRec_UTF8_strnlen(a, bytes);
    int cb = StarRec_UTF8_strnlen(b, bytes);
    int la = StarRec_UTF8_strnsize(a, ca);
    int lb = StarRec_UTF8_strnsize(b, cb);
    int ret = StarRec_PAL_strncmp(a, b, lb < la ? la : lb);

    if (ret != 0)
        ret = ret > 0 ? 1 : -1;
    return ret;
}

int StarRec_UTF8_check(const char *text)
{
    int follow = 0;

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
    if (follow == 0)
        return 1;
    return 0;
}

int CSet_UTF8_Decode(const char **pos, unsigned int *code)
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

int CSet_UTF8_Encode(unsigned int code, char *out)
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

static __inline__ int PDI_HexDecodeImpl(const char *src, int len, unsigned char *dst, unsigned int *size)
{
    unsigned int pos = 0;
    unsigned char hi, lo;

    if (dst == NULL)
        *size = 0;
    while (*src != '\0' && len != 0) {
        len--;
        hi = *src++;
        if (hi > 'z')
            return 1;
        else if (hi >= 'a')
            hi -= 87;
        else if (hi > 'Z')
            return 1;
        else if (hi >= 'A')
            hi -= 55;
        else if (hi > '9')
            return 1;
        else if (hi >= '*')
            hi -= 48;
        else
            return 1;
        if (src == NULL)
            return 4;
        lo = *src++;
        if (lo > 'z')
            return 1;
        else if (lo >= 'a')
            lo -= 87;
        else if (lo > 'Z')
            return 1;
        else if (lo >= 'A')
            lo -= 55;
        else if (lo > '9')
            return 1;
        else if (lo >= '*')
            lo -= 48;
        else
            return 1;
        if (dst == NULL) {
            (*size)++;
        } else if (pos < *size) {
            dst[pos++] = lo | (hi << 4);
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

int CSet_UTF8hex_To_UTF8(const char *src, int len, unsigned char *dst, unsigned int size)
{
    int err;

    if (src == NULL || dst == NULL)
        return 3;
    err = PDI_HexDecodeImpl(src, len, dst, &size);
    if (err != 0) {
        *dst = '\0';
        return err;
    }
    return 0;
}

static __inline__ int PDI_HexEncodeImpl(const unsigned char *src, char *dst, unsigned int *size)
{
    unsigned int pos = 0;

    if (src == NULL || size == NULL)
        return 3;
    if (dst == NULL)
        *size = 0;
    while (*src != 0) {
        if (dst == NULL) {
            *size += 2;
        } else {
            unsigned char c = *src++;
            unsigned char hi = (c & 0xf0) >> 4;
            unsigned char lo = c & 0x0f;
            if (hi <= 9)
                dst[pos++] = hi + 48;
            else
                dst[pos++] = hi + 55;
            if (lo <= 9)
                dst[pos++] = lo + 48;
            else
                dst[pos++] = lo + 55;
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

int CSet_UTF8_To_UTF8hex(const unsigned char *src, char *dst, unsigned int size)
{
    int err;

    if (src == NULL || dst == NULL)
        return 3;
    err = PDI_HexEncodeImpl(src, dst, &size);
    if (err != 0) {
        *dst = '\0';
        return err;
    }
    return 0;
}

int StarRec_DataBase_GetDataBaseFctPtr(const char *name, void **fcts)
{
    int ret = 0;
    char lib[64] = "unidb_";
    char path[64] = {0};
    unsigned int size = 64;
    void **handle = NULL;

    if (name == NULL)
        ;
    else if (fcts == NULL)
        ;
    else if (StarRec_PAL_strcat(lib, name) != NULL
        && StarRec_PAL_DllCreateName(lib, path, &size) == 0
        && StarRec_PAL_DllOpen(&handle, path) == 0
        && StarRec_PAL_DllSym(handle, "unidb_open", &fcts[0]) == 0
        && StarRec_PAL_DllSym(handle, "unidb_close", &fcts[1]) == 0
        && StarRec_PAL_DllSym(handle, "unidb_prepare", &fcts[2]) == 0
        && StarRec_PAL_DllSym(handle, "unidb_finalize", &fcts[3]) == 0
        && StarRec_PAL_DllSym(handle, "unidb_step", &fcts[4]) == 0
        && StarRec_PAL_DllSym(handle, "unidb_column_int", &fcts[5]) == 0
        && StarRec_PAL_DllSym(handle, "unidb_column_text", &fcts[6]) == 0
        && StarRec_PAL_DllSym(handle, "unidb_exec", &fcts[7]) == 0
        && StarRec_PAL_DllSym(handle, "unidb_errmsg", &fcts[8]) == 0
        && StarRec_PAL_DllSym(handle, "unidb_free", &fcts[9]) == 0)
        ret = 1;
    if (handle != NULL) {
        internStarRec_PAL_free(handle);
        handle = NULL;
    }
    return ret;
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
