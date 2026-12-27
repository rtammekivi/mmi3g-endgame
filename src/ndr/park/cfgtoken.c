#include <stdio.h>

int cfgEscape(struct CfgTokenizer *t, char *dst, char *src) __asm__("FUN_0806d108");

static __inline__ char hexValue(char c)
{
    if ((unsigned char)(c - '0') <= 9)
        return c - '0';
    if ((unsigned char)(c - 'A') <= 5)
        return c - 'A' + 10;
    if ((unsigned char)(c - 'a') <= 5)
        return c - 'a' + 10;
    return -1;
}

int cfgEscape(struct CfgTokenizer *t, char *dst, char *src)
{
    int n = 0;
    int high = 1;
    int state = -1;
    char c;
    if (src == 0 || dst == 0)
        return -1;
    while (*src != 0) {
        switch (state) {
            case 0: {
                if (*src == '"')
                    return n;
                *dst++ = *src++;
                n++;
                break;
            }
            default: {
                c = *src;
                if (c == '"') {
                    state = 0;
                    src++;
                } else if (c == ' ' || c == '\b') {
                    src++;
                    continue;
                } else if (c == '0') {
                    if (src[1] == 'x' || src[1] == 'X') {
                        src += 2;
                        state = 1;
                        continue;
                    }
                    char v;
                    if (sscanf(src, "%c", &v) == 1) {
                        *dst = v;
                        return 1;
                    }
                    return -1;
                } else {
                    char w;
                    if (sscanf(src, "%c", &w) == 1) {
                        *dst = w;
                        return 1;
                    }
                    return -1;
                }
                break;
            }
            case 1: {
                c = *src;
                if (c == ' ' || c == '\b') {
                    src++;
                    continue;
                }
                if (high) {
                    int v;
                    v = hexValue(*src++);
                    if (v < 0)
                        return n;
                    if (*src == 0) {
                        *dst = v;
                        return n + 1;
                    }
                    *dst = v << 4;
                    high = 1 - high;
                } else {
                    int v;
                    if (*src < '0' || *src > 'f')
                        return n;
                    v = hexValue(*src++);
                    if (v < 0)
                        return n;
                    n++;
                    *dst += v;
                    dst++;
                    high = 1 - high;
                }
                break;
            }
        }
    }
    return n;
}
