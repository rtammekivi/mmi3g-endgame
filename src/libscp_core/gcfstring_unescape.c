#include "scp.h"

int dynstring_append(void *ds, const char *fmt, ...);
int GCFString_Unescape(const char *s, void *out);
extern const char fmtString[] __asm__("d_000486d8") __attribute__((visibility("hidden")));

int GCFString_Unescape(const char *s, void *out)
{
    char buf[24];
    char *p = buf;
    int esc = 0;
    int n;
    const char *q;
    unsigned char c;

    if (s == NULL || out == NULL) {
        return 1;
    }
    for (q = s; *q != 0; q++) {
        if (esc) {
            switch (c = *q) {
            case 'a':
                *p++ = 7;
                esc = 0;
                break;
            case 'b':
                *p++ = 8;
                esc = 0;
                break;
            case 't':
                *p++ = 9;
                esc = 0;
                break;
            case 'n':
                *p++ = 10;
                esc = 0;
                break;
            case 'v':
                *p++ = 11;
                esc = 0;
                break;
            case 'f':
                *p++ = 12;
                esc = 0;
                break;
            case 'r':
                *p++ = 13;
                esc = 0;
                break;
            case '\'':
            case '\\':
                *p++ = c;
                esc = 0;
                break;
            case 'x':
                q++;
                if ((unsigned char)(*q - '0') > 1) {
                    return 2;
                }
                *p = *q - '0';
                q++;
                if ((unsigned char)(*q - '0') <= 9) {
                    *p += *q - '0';
                } else if ((unsigned char)(*q - 'a') <= 5) {
                    *p += *q - 'a' + 10;
                } else if ((unsigned char)(*q - 'A') <= 5) {
                    *p += *q - 'A' + 10;
                } else {
                    return 2;
                }
                p++;
                esc = 0;
                break;
            default:
                return 2;
            }
        } else if (*q == '\\') {
            esc = 1;
        } else {
            *p = *q;
            p++;
        }
        n = p - buf;
        if (n > 20) {
            buf[n] = 0;
            if (dynstring_append(out, fmtString, buf) != 0) {
                return 4;
            }
            p = buf;
        }
    }
    n = p - buf;
    if (n != 0) {
        buf[n] = 0;
        if (dynstring_append(out, fmtString, buf) != 0) {
            return 4;
        }
    }
    return 0;
}
