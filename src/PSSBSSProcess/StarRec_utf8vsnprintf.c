/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse --param max-cse-path-length=3 */
#include <stdarg.h>

int StarRec_PAL_strlen(const char *s);

extern const char utf8_digits[] __asm__("d_083a08f0");

static __inline__ char *sCopyText(char *buf, const unsigned char **fmt, int *size)
{
    if (buf != 0 && *fmt != 0) {
        const unsigned char *p = *fmt;

        while ((*p != '\0') & (*p != '%')) {
            if (*size > 0)
                *buf++ = *p;
            (*size)--;
            p++;
        }
        *fmt = p;
    }
    return buf;
}

static __inline__ char *sPutChar(char *buf, unsigned char ch, int width, int left, int *size)
{
    if (buf == 0 || ch == 0)
        ;
    else {
        int n = width - 1;

        if (!left)
            while (n > 0) {
                if (*size > 0)
                    *buf++ = ' ';
                n--;
                (*size)--;
            }
        if (*size > 0)
            *buf++ = ch;
        (*size)--;
        if (left == 1)
            while (n > 0) {
                if (*size > 0)
                    *buf++ = ' ';
                n--;
                (*size)--;
            }
    }
    return buf;
}

static __inline__ char *sPutInt(char *buf, int val, int left, unsigned char pad, int width, int *size)
{
    int n = 0;
    if (buf != 0) {
        int t = val;
        int i;
        char *p;

        if (val < 0)
            n = 1;
        do {
            n++;
            t /= 10;
        } while (t != 0);
        if (!left) {
            if (val < 0 && pad == '0') {
                if (*size > 0)
                    *buf++ = '-';
                n--;
                (*size)--;
                if (width > 0)
                    width--;
            }
            for (i = width - n; i > 0; i--) {
                if (*size > 0)
                    *buf++ = pad;
                (*size)--;
            }
        }
        if (val < 0) {
            if (*size > 0)
                *buf++ = '-';
            n--;
            (*size)--;
            if (width > 0)
                width--;
        }
        *size -= n;
        if (*size > 0) {
            p = buf + n - 1;
            buf += n;
            t = val;
            do {
                __asm__ ("" : : "r" (p));
                if (t < 0) *p = utf8_digits[-(t % 10)]; else *p = (t % 10)[utf8_digits];
                p--;
                t /= 10;
            } while (t != 0);
        }
        if (left == 1)
            for (i = width - n; i > 0; i--) {
                if (*size > 0)
                    *buf++ = ' ';
                (*size)--;
            }
    }
    return buf;
}

static __inline__ char *sPutString(char *buf, const char *s, int width, int left, int *size)
{
    if (buf == 0 || s == 0)
        ;
    else {
        int n = width - StarRec_PAL_strlen(s);

        if (!left)
            while (n > 0) {
                if (*size > 0)
                    *buf++ = ' ';
                n--;
                (*size)--;
            }
        while (*s != '\0') {
            if (*size > 0)
                *buf++ = *s;
            s++;
            (*size)--;
        }
        if (left == 1)
            while (n > 0) {
                if (*size > 0)
                    *buf++ = ' ';
                n--;
                (*size)--;
            }
    }
    return buf;
}

int StarRec_utf8vsnprintf(char *buf, int len, const unsigned char *format, va_list ap)
{
    const unsigned char *fmt = format;
    int size = len;
    int ret = 0;
    char *start;
    unsigned char c;
    int go = 1;
    int width;
    int left;
    unsigned char pad;

    if (buf == 0 || format == 0)
        ret = 2;
    else if (len == 0)
        ret = 1;
    else {
        start = buf;
        do {
            buf = sCopyText(buf, &fmt, &size);
            if (size <= 0) {
                go = 0;
                ret = 1;
            } else if (*fmt == '\0')
                go = 0;
            else {
                fmt++;
                width = 0;
                left = 0;
                pad = ' ';
                if (*fmt == '-') {
                    fmt++;
                    left = 1;
                }
                if (*fmt == '0') {
                    fmt++;
                    pad = '0';
                }
                if (*fmt == '-') {
                    fmt++;
                    left = 1;
                }
                if (*fmt == '*') {
                    width = va_arg(ap, int);
                    if (width < 0) {
                        width = -width;
                        left = 1;
                    }
                    fmt++;
                } else {
                    if (*fmt == '0') {
                        fmt++;
                        pad = '0';
                    }
                    while ((unsigned char)(*fmt - '0') <= 9)
                        width = width * 10 + *fmt++ - '0';
                }
                c = *fmt;
                switch (c) {
                case 'c':
                    buf = sPutChar(buf, (unsigned char)va_arg(ap, int), width, left, &size);
                    if (size <= 0) {
                        go = 0;
                        ret = 1;
                    }
                    fmt++;
                    break;
                case 'd':
                    buf = sPutInt(buf, va_arg(ap, int), left, pad, width, &size);
                    if (size <= 0) {
                        go = 0;
                        ret = 1;
                    }
                    fmt++;
                    break;
                case 's':
                    buf = sPutString(buf, va_arg(ap, const char *), width, left, &size);
                    if (size <= 0) {
                        go = 0;
                        ret = 1;
                    }
                    fmt++;
                    break;
                case '%':
                    if (size > 1) {
                        *buf++ = c;
                        __asm__ ("" : : "r" (buf));
                        size--;
                    } else {
                        ret = 1;
                        go = 0;
                    }
                    fmt++;
                    break;
                default:
                    go = 0;
                    ret = 2;
                    break;
                }
            }
        } while (go == 1);
        if (ret == 0) {
            if (size > 0)
                *buf = '\0';
            else {
                *start = '\0';
                ret = 1;
            }
        } else
            *start = '\0';
    }
    return ret;
}
