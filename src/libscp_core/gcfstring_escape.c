#include "scp.h"

int dynstring_append(void *out, const char *format, ...);
int GCFString_Escape(const char *s, void *out);

static const char *hexDigits = "0123456789ABCDEF";
const char fmtString[] __attribute__((visibility("hidden"), aligned(4))) = "%s";

int GCFString_Escape(const char *s, void *out)
{
    void *o = out;
    char buf[25];
    char *p = buf;
    char *t;
    int n;
    char c;
    unsigned uc;
    unsigned hi;

    if (s == NULL || o == NULL) {
        return 1;
    }
    while (*s != 0) {
        switch ((unsigned char)*s) {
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
            c = *s;
            uc = (unsigned char)c;
            if (uc <= 31) {
                register unsigned b __asm__ ("r7");

                *p++ = '\\';
                *p++ = 'x';
                b = uc;
                hi = b / 16;
                t = p++;
                *t = hexDigits[hi];
                t = p++;
                b -= hi * 16;
                *t = hexDigits[b];
            } else {
                *p++ = c;
            }
            break;
        }
        n = p - buf;
        if (n > 20) {
            buf[n] = 0;
            if (dynstring_append(o, fmtString, buf) != 0) {
                return 4;
            }
            p = buf;
        }
        s++;
    }
    n = p - buf;
    if (n != 0) {
        buf[n] = 0;
        if (dynstring_append(o, fmtString, buf) != 0) {
            return 4;
        }
    }
    return 0;
}
