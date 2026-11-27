#include <stdarg.h>
#include "gcf.h"

#define GCF_STRING_CHUNK 128

char GCFString_Digits[] = "0123456789";
static const char *hexDigits = "0123456789ABCDEF";

int GCFString_Grow(GCFString *str, int size)
{
    int ret = 0;
    char *data;

    if (str == NULL || size == 0) {
        ret = 1;
    } else {
        data = internStarRec_PAL_realloc(str->data, str->size + size + 1);
        if (data == NULL) {
            ret = 2;
        } else {
            str->data = data;
            str->size += size;
        }
    }
    return ret;
}

int GCFString_Create(GCFString **str)
{
    int ret = 0;
    GCFString *s;

    if (str == NULL || *str != NULL) {
        ret = 1;
    } else {
        s = internStarRec_PAL_calloc(1, sizeof(GCFString));
        if (s == NULL) {
            ret = 2;
        } else {
            s->length = 0;
            s->reserved = 0;
            s->data = internStarRec_PAL_calloc(GCF_STRING_CHUNK, 1);
            if (s->data == NULL) {
                s->size = 0;
                internStarRec_PAL_free(s);
                ret = 2;
            } else {
                s->size = GCF_STRING_CHUNK;
                *str = s;
            }
        }
    }
    return ret;
}

int GCFString_Reserve(GCFString *str, int size)
{
    int ret = 0;
    int avail;

    if (str == NULL) {
        ret = 1;
    } else {
        avail = str->size - str->length;
        if (avail < size)
            ret = GCFString_Grow(str, (((unsigned int)(size - avail) >> 7) + 1) << 7);
    }
    return ret;
}

int GCFString_Clear(GCFString *str)
{
    int ret = 0;

    if (str == NULL) {
        ret = 1;
    } else {
        StarRec_PAL_memset(str->data, 0, str->size);
        str->length = 0;
        str->reserved = 0;
    }
    return ret;
}

int GCFString_Destroy(GCFString **str)
{
    int ret = 0;

    if (str == NULL || *str == NULL) {
        ret = 1;
    } else {
        (*str)->length = 0;
        (*str)->reserved = 0;
        if ((*str)->size != 0 && (*str)->data != NULL) {
            internStarRec_PAL_free((*str)->data);
            (*str)->data = NULL;
            (*str)->size = 0;
        }
        internStarRec_PAL_free(*str);
        *str = NULL;
    }
    return ret;
}

int GCFString_VFormat(char *buf, int size, const unsigned char *format, va_list args);

int GCFString_Printf(GCFString *str, const char *format, ...)
{
    int ret = 0;
    int again = 1;
    int err;
    va_list args;

    if (str == NULL || format == NULL) {
        ret = 1;
    } else {
        str->length = 0;
        do {
            va_start(args, format);
            err = GCFString_VFormat(str->data + str->length, str->size - str->length, (const unsigned char *)format, args);
            if (err == 0) {
                ret = 0;
                again = 0;
            } else if (err == 1) {
                if (GCFString_Grow(str, GCF_STRING_CHUNK) != 0) {
                    ret = 2;
                    again = 0;
                }
            } else {
                ret = 3;
                again = 0;
            }
        } while (again == 1);
        if (ret == 0)
            str->length = StarRec_PAL_strlen(str->data);
    }
    return ret;
}

int GCFString_Appendf(GCFString *str, const char *format, ...)
{
    int ret = 0;
    int again = 1;
    int err;
    va_list args;

    if (str == NULL || format == NULL) {
        ret = 1;
    } else {
        do {
            va_start(args, format);
            err = GCFString_VFormat(str->data + str->length, str->size - str->length, (const unsigned char *)format, args);
            if (err == 0) {
                ret = 0;
                again = 0;
            } else if (err == 1) {
                if (GCFString_Grow(str, GCF_STRING_CHUNK) != 0) {
                    ret = 2;
                    again = 0;
                }
            } else {
                ret = 3;
                again = 0;
            }
        } while (again == 1);
        if (ret == 0)
            str->length = StarRec_PAL_strlen(str->data);
    }
    return ret;
}

int GCFString_AppendN(GCFString *str, const char *text, int len)
{
    int ret = 0;

    if (str == NULL) {
        ret = 1;
    } else if (text == NULL) {
        ret = 1;
    } else if (*text == '\0') {
        ret = 1;
    } else if (len == 0) {
        ret = 1;
    } else if (GCFString_Reserve(str, len + 1) != 0) {
        ret = 2;
    } else {
        StarRec_PAL_strncpy(str->data + str->length, text, len);
        str->data[str->length + len] = '\0';
        str->length += len;
    }
    return ret;
}

int GCFString_Append(GCFString *str, const char *text)
{
    int ret = 1;

    if (str != NULL) {
        if (text != NULL) {
            if (*text != '\0')
                ret = GCFString_AppendN(str, text, StarRec_PAL_strlen(text));
        }
    }
    return ret;
}

int GCFString_Copy(GCFString *str, char *dst)
{
    int ret = 0;

    if (str == NULL || dst == NULL) {
        ret = 1;
    } else {
        StarRec_PAL_memcpy(dst, str->data, str->length);
        dst[str->length] = '\0';
    }
    return ret;
}

int GCFString_Length(GCFString *str)
{
    int ret = -1;

    if (str != NULL)
        ret = str->length;
    return ret;
}

int GCFString_Available(GCFString *str)
{
    int ret = -1;

    if (str != NULL)
        ret = str->size - str->length;
    return ret;
}

static __inline char *copyText(char *buf, const unsigned char **format, int *size)
{
    const unsigned char *f;

    if (buf != NULL && *format != NULL) {
        f = *format;
        while (*f != '\0' && *f != '%') {
            if (*size > 0)
                *buf++ = *f;
            f++;
            (*size)--;
        }
        *format = f;
    }
    return buf;
}

static __inline char *putInt(char *buf, int value, int left, char pad, int width, int *size)
{
    int digits = 0;
    int n;
    int i;
    char *p;

    if (buf != NULL) {
        n = value;
        if (value < 0)
            digits++;
        do {
            digits++;
            n /= 10;
        } while (n != 0);
        if (!left) {
            if (value < 0 && pad == '0') {
                if (*size > 0)
                    *buf++ = '-';
                (*size)--;
                digits--;
                if (width > 0)
                    width--;
            }
            for (i = width - digits; i > 0; i--) {
                if (*size > 0)
                    *buf++ = pad;
                (*size)--;
            }
        }
        if (value < 0) {
            if (*size > 0)
                *buf++ = '-';
            (*size)--;
            digits--;
            if (width > 0)
                width--;
        }
        *size -= digits;
        if (*size > 0) {
            p = buf + digits - 1;
            buf += digits;
            n = value;
            do {
                if (n < 0) {
                    *p = GCFString_Digits[-(n % 10)];
                    p--;
                } else {
                    char ch = GCFString_Digits[n % 10];
                    asm ("" : : "r" (ch));
                    *p = ch;
                    p--;
                }
                n /= 10;
            } while (n != 0);
        }
        if (left == 1) {
            for (i = width - digits; i > 0; i--) {
                if (*size > 0)
                    *buf++ = ' ';
                (*size)--;
            }
        }
    }
    return buf;
}

static __inline char *putChar(char *buf, unsigned char c, int width, int left, int *size)
{
    if (buf == NULL || c == '\0') {
    } else {
        width--;
        if (!left) {
            for (; width > 0; width--) {
                if (*size > 0)
                    *buf++ = ' ';
                (*size)--;
            }
        }
        if (*size > 0)
            *buf++ = c;
        (*size)--;
        if (left == 1) {
            for (; width > 0; width--) {
                if (*size > 0)
                    *buf++ = ' ';
                (*size)--;
            }
        }
    }
    return buf;
}

static __inline char *putString(char *buf, const char *s, int width, int left, int *size)
{
    int n;

    if (buf == NULL || s == NULL) {
    } else {
        n = width - StarRec_PAL_strlen(s);
        if (!left) {
            for (; n > 0; n--) {
                if (*size > 0)
                    *buf++ = ' ';
                (*size)--;
            }
        }
        for (; *s != '\0'; s++) {
            if (*size > 0)
                *buf++ = *s;
            (*size)--;
        }
        if (left == 1) {
            for (; n > 0; n--) {
                if (*size > 0)
                    *buf++ = ' ';
                (*size)--;
            }
        }
    }
    return buf;
}

int GCFString_VFormat(char *buf, int len, const unsigned char *format, va_list args)
{
    int size = len;
    char *start;
    int again = 1;
    int ret = 0;
    int width;
    int left;
    char pad;

    if (buf == NULL || format == NULL) {
        ret = 2;
    } else if (len == 0) {
        ret = 1;
    } else {
        start = buf;
        do {
            buf = copyText(buf, &format, &size);
            if (size <= 0) {
                ret = 1;
                again = 0;
            } else if (*format == '\0') {
                again = 0;
            } else {
                format++;
                width = 0;
                left = 0;
                pad = ' ';
                if (*format == '-') {
                    format++;
                    left = 1;
                }
                if (*format == '0') {
                    format++;
                    pad = '0';
                }
                if (*format == '-') {
                    format++;
                    left = 1;
                }
                if (*format == '*') {
                    width = va_arg(args, int);
                    if (width < 0) {
                        width = -width;
                        left = 1;
                    }
                    format++;
                } else {
                    if (*format == '0') {
                        format++;
                        pad = '0';
                    }
                    while ((unsigned char)(*format - '0') <= 9)
                        width = width * 10 + *format++ - '0';
                }
                switch (*format) {
                case 'c':
                    buf = putChar(buf, va_arg(args, int), width, left, &size);
                    if (size <= 0) {
                        ret = 1;
                        again = 0;
                    }
                    format++;
                    break;
                case 'd':
                    buf = putInt(buf, va_arg(args, int), left, pad, width, &size);
                    if (size <= 0) {
                        ret = 1;
                        again = 0;
                    }
                    format++;
                    break;
                case 's':
                    buf = putString(buf, va_arg(args, const char *), width, left, &size);
                    if (size <= 0) {
                        ret = 1;
                        again = 0;
                    }
                    format++;
                    break;
                case '%':
                    if (size > 1) {
                        *buf++ = '%';
                        size--;
                    } else {
                        ret = 1;
                        again = 0;
                    }
                    format++;
                    break;
                default:
                    ret = 2;
                    again = 0;
                    break;
                }
            }
        } while (again == 1);
        if (ret == 0) {
            if (size > 0) {
                *buf = '\0';
            } else {
                *start = '\0';
                ret = 1;
            }
        } else {
            *start = '\0';
        }
    }
    return ret;
}

int GCFString_AppendQuoted(const unsigned char *text, GCFString *str)
{
    int ret;
    char tmp[25];
    char *p = tmp;
    int c = 0;
    int len;
    int err;

    if (text == NULL || str == NULL) {
        ret = 1;
    } else {
        for (; *text != '\0'; text++) {
            switch (*text) {
            case '\a':
                *p++ = '\\';
                *p++ = 'a';
                break;
            case '\b':
                *p++ = '\\';
                *p++ = 'b';
                break;
            case '\t':
                *p++ = '\\';
                *p++ = 't';
                break;
            case '\n':
                *p++ = '\\';
                *p++ = 'n';
                break;
            case '\v':
                *p++ = '\\';
                *p++ = 'v';
                break;
            case '\f':
                *p++ = '\\';
                *p++ = 'f';
                break;
            case '\r':
                *p++ = '\\';
                *p++ = 'r';
                break;
            case '\\':
                *p++ = '\\';
                *p++ = '\\';
                break;
            case '\'':
                *p++ = '\\';
                *p++ = '\'';
                break;
            default:
                if (*text < ' ') {
                    c = *text;
                    *p++ = '\\';
                    *p++ = 'x';
                    *p++ = hexDigits[c / 16];
                    *p++ = hexDigits[c % 16];
                } else {
                    *p++ = *text;
                }
            }
            if (p - tmp > 20) {
                tmp[p - tmp] = '\0';
                err = GCFString_Appendf(str, "%s", tmp);
                p = tmp;
                if (err != 0)
                    return 4;
            }
        }
        len = p - tmp;
        if (len != 0) {
            tmp[len] = '\0';
            if (GCFString_Appendf(str, "%s", tmp) != 0)
                return 4;
        }
        ret = 0;
    }
    return ret;
}

int GCFString_AppendUnquoted(const char *text, GCFString *str)
{
    int ret;
    const char *s;
    char tmp[24];
    char *p = tmp;
    int escape = 0;
    int len;
    int c;

    if (text == NULL || str == NULL) {
        ret = 1;
    } else {
        for (s = text; *s != '\0'; s++) {
            if (escape) {
                switch (c = (unsigned char)*s) {
                case 'a':
                    *p++ = '\a';
                    break;
                case 'b':
                    *p++ = '\b';
                    break;
                case 'f':
                    *p++ = '\f';
                    break;
                case 't':
                    *p++ = '\t';
                    break;
                case 'n':
                    *p++ = '\n';
                    break;
                case 'v':
                    *p++ = '\v';
                    break;
                case 'r':
                    *p++ = '\r';
                    break;
                case '\'':
                case '\\':
                    *p++ = c;
                    break;
                case 'x':
                    s++;
                    if (*s < '0' || *s > '1')
                        return 2;
                    *p = *s - '0';
                    s++;
                    if (*s >= '0' && *s <= '9')
                        *p += *s - '0';
                    else if (*s >= 'a' && *s <= 'f')
                        *p += *s - 'a' + 10;
                    else if (*s >= 'A' && *s <= 'F')
                        *p += *s - 'A' + 10;
                    else
                        return 2;
                    p++;
                    break;
                default:
                    return 2;
                }
                escape = 0;
            } else if (*s == '\\') {
                escape = 1;
            } else {
                *p++ = *s;
            }
            if (p - tmp > 20) {
                tmp[p - tmp] = '\0';
                if (GCFString_Appendf(str, "%s", tmp) != 0)
                    return 4;
                p = tmp;
            }
        }
        len = p - tmp;
        if (len != 0) {
            tmp[len] = '\0';
            if (GCFString_Appendf(str, "%s", tmp) != 0)
                return 4;
        }
        ret = 0;
    }
    return ret;
}
