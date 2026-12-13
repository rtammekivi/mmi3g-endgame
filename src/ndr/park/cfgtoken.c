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
        if (state == 0) {
            if (*src == '"')
                return n;
            *dst++ = *src++;
            n++;
        } else if (state == 1) {
            c = *src;
            if (c == ' ' || c == '\b') {
                src++;
                continue;
            }
            if (high) {
                char v = hexValue(*src++);
                if (v < 0)
                    return n;
                if (*src == 0) {
                    *dst = v;
                    return n + 1;
                }
                *dst = v << 4;
                high = 1 - high;
            } else {
                if (c < '0' || c > 'f')
                    return n;
                char v = hexValue(*src++);
                if (v < 0)
                    return n;
                *dst++ += v;
                high = 1 - high;
                n++;
            }
        } else {
            c = *src;
            if (c == '"')
                state = 0;
            else if (c == ' ' || c == '\b')
                ;
            else if (c == '0') {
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
                char w[1];
                if (sscanf(src, "%c", w) == 1) {
                    *dst = w[0];
                    return 1;
                }
                return -1;
            }
            src++;
        }
    }
    return n;
}

char *cfgTrim(struct CfgTokenizer *t, char *s, const char *delim) __asm__("FUN_0806d2c4");

char *cfgTrim(struct CfgTokenizer *t, char *s, const char *delim)
{
    char *start;
    char *end;
    char c;
    if (delim == 0 || s == 0)
        return 0;
    end = s + strlen(s);
    c = *s;
    start = 0;
    while (s < end && c != 0) {
        const char *d = delim;
        int found = 0;
        char x;
        while ((x = *d++) != 0)
            if (x == c) {
                found = 1;
                break;
            }
        if (!found) {
            start = s;
            break;
        }
        *s = 0;
        s++;
        c = *s;
    }
    if (s == end)
        return 0;
    end--;
    c = *end;
    while (end > start && c != 0) {
        const char *d = delim;
        int found = 0;
        char x;
        while ((x = *d++) != 0)
            if (x == c) {
                found = 1;
                break;
            }
        if (!found)
            break;
        *end = 0;
        end--;
        c = *end;
    }
    return start;
}
