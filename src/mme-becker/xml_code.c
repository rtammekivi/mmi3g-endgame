#include <wchar.h>
#include "xml.h"

int xmldecode(const char *src, int len, char *dst, int dstlen)
{
    const char *p;
    int n;

    if (len == 0)
        len = strlen(src);
    if (dstlen > 0)
        *dst = 0;
    wctomb(NULL, 0);
    p = src;
    n = 0;
    while (len-- != 0) {
        char mb[MB_CUR_MAX];
        int c = *p++;
        int i;

        if (c == '&') {
            char *end;

            for (i = 0; i < len && p[i] && p[i] != ';'; i++)
                ;
            if (p[i] != ';')
                break;
            if (strncmp(p, "amp;", 4) == 0) {
                c = '&';
            } else if (strncmp(p, "gt;", 3) == 0) {
                c = '>';
            } else if (strncmp(p, "lt;", 3) == 0) {
                c = '<';
            } else if (strncmp(p, "apos;", 5) == 0) {
                c = '\'';
            } else if (strncmp(p, "quot;", 5) == 0) {
                c = '"';
            } else if (*p == '#') {
                int base = 10;
                const char *q = p + 1;

                if (*q == 'x') {
                    base = 16;
                    q++;
                } else if ((unsigned char)(*q - '0') > 9) {
                    break;
                }
                c = strtol(q, &end, base);
                if (*end != ';')
                    break;
            }
            p += i + 1;
            len -= i + 1;
        }
        i = wctomb(mb, c);
        if (i != -1) {
            int end = n + 1;

            if (dstlen - end >= i) {
                memcpy(dst + n, mb, i);
                dst[n + i] = 0;
            }
            n += i;
        }
    }
    return n;
}

int xmlencode(const char *src, int len, char *dst, int dstlen)
{
    char tmp[20];
    wchar_t wc;
    int n;

    if (len == 0)
        len = strlen(src);
    if (dstlen > 0)
        *dst = 0;
    mbtowc(NULL, NULL, 0);
    n = 0;
    while (len != 0) {
        const char *s;
        int k;
        int end;

        k = mbtowc(&wc, src, len);
        if (k == 0 || k == -2)
            break;
        if (k == -1)
            return -1;
        src += k;
        len -= k;
        switch (wc) {
        case '&':
            s = "&amp;";
            k = 5;
            break;
        case '<':
            s = "&lt;";
            k = 4;
            break;
        case '>':
            s = "&gt;";
            k = 4;
            break;
        case '\'':
            s = "&apos;";
            k = 6;
            break;
        case '"':
            s = "&quot;";
            k = 6;
            break;
        default:
            if (wc < 0x20 && wc != '\t' && wc != '\n' && wc != '\r') {
                errno = EINVAL;
                return -1;
            }
            s = tmp;
            if (wc < 0x7f) {
                tmp[0] = wc;
                tmp[1] = 0;
                k = 1;
            } else {
                k = sprintf(tmp, "&#x%X;", wc);
            }
            break;
        }
        end = n + 1;
        if ((unsigned)(dstlen - end) >= (unsigned)k)
            strcpy(dst + n, s);
        n += k;
    }
    return n;
}
