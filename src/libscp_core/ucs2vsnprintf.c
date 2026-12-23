#include "scp.h"
#include <stdarg.h>

static unsigned short ucs2_digits[] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 0 };

int StarRec_UCS2vsnprintf(unsigned short *buf, int len, const unsigned short *format, va_list ap);

static __inline__ unsigned short *sCopyText(unsigned short *buf, const unsigned short **fmt, int *size)
{
    if (buf != 0 && *fmt != 0) {
        const unsigned short *p = *fmt;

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

static __inline__ unsigned short *sPutChar(unsigned short *buf, unsigned short ch, int width, int left, int *size)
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

static __inline__ unsigned short *sPutInt(unsigned short *buf, int val, int left, unsigned short pad, int width, int *size)
{
    int n = 0;
    if (buf != 0) {
        int t = val;
        int i;
        unsigned short *p;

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
            i = width - n;
            while (i > 0) {
                i--;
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
                if (t < 0)
                    *p-- = (-(t % 10))[ucs2_digits];
                else
                    *p-- = ucs2_digits[t % 10];
                t /= 10;
            } while (t != 0);
        }
        if (left == 1)
        {
            i = width - n;
            while (i > 0) {
                i--;
                if (*size > 0)
                    *buf++ = ' ';
                (*size)--;
            }
        }
    }
    return buf;
}

static __inline__ unsigned short *sPutString(unsigned short *buf, const unsigned short *s, int width, int left, int *size)
{
    if (buf == 0 || s == 0)
        ;
    else {
        int n = width - StarRec_UCS2strlen(s);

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

int StarRec_UCS2vsnprintf(unsigned short *buf, int len, const unsigned short *format, va_list ap)
{
    const unsigned short *fmt = format;
    int size = len;
    unsigned short *start;
    int go = 1;
    int ret = 0;
    unsigned short c;
    int width;
    int left;
    unsigned short pad;

    if (buf == 0 || format == 0)
        ret = 2;
    else if (len == 0)
        ret = 1;
    else {
        start = buf;
        do {
            buf = sCopyText(buf, &fmt, &size);
            if (size <= 0) {
                ret = 1;
                go = 0;
            } else if (*fmt == '\0')
                go = 0;
            else {
                width = 0;
                left = 0;
                pad = ' ';
                fmt++;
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
                    while ((unsigned short)(*fmt - '0') <= 9)
                        width = width * 10 + *fmt++ - '0';
                }
                c = *fmt;
                switch (c) {
                case 'c':
                    buf = sPutChar(buf, (unsigned short)va_arg(ap, int), width, left, &size);
                    if (size <= 0) {
                        ret = 1;
                        go = 0;
                    }
                    fmt++;
                    break;
                case 'd':
                    buf = sPutInt(buf, va_arg(ap, int), left, pad, width, &size);
                    if (size <= 0) {
                        ret = 1;
                        go = 0;
                    }
                    fmt++;
                    break;
                case 's':
                    buf = sPutString(buf, va_arg(ap, const unsigned short *), width, left, &size);
                    if (size <= 0) {
                        ret = 1;
                        go = 0;
                    }
                    fmt++;
                    break;
                case '%':
                    if (size > 0)
                        *buf++ = c;
                    size--;
                    if (size <= 0) {
                        ret = 1;
                        go = 0;
                    }
                    fmt++;
                    break;
                default:
                    ret = 2;
                    go = 0;
                    break;
                }
            }
        } while (go == 1);
        if (ret == 0) {
            if (size >= 0) {
                if (size > 0)
                    *buf = '\0';
                size--;
            } else {
                ret = 1;
                *start = '\0';
            }
        } else
            *start = '\0';
    }
    return ret;
}
