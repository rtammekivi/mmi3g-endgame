/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-rerun-cse-after-loop -fweb -fno-builtin */
#include <string.h>

struct CfgTokenizer {
    const void *vptr;
    char *save;
    char *end;
    char *cur;
};

int cfgStrip(struct CfgTokenizer *t, char *dst, char *src) __asm__("FUN_0806cf90");
char *cfgToken(struct CfgTokenizer *t, char *s, const char *delim, int mode) __asm__("FUN_0806d010");
char *cfgTrim(struct CfgTokenizer *t, char *s, const char *delim) __asm__("FUN_0806d2c4");

int cfgStrip(struct CfgTokenizer *t, char *dst, char *src)
{
    int n = 0;
    int comment = 0;
    char c;
    if (src == 0 || dst == 0)
        return 0;
    while ((c = *src++) != 0) {
        if (c == '/') {
            c = *src++;
            if (c == '/')
                comment = 1;
            else if (!comment) {
                *dst++ = '/';
                n++;
                if (c == -1)
                    break;
                *dst++ = c;
                n++;
            }
        } else if (c == '\n' || c == '\r')
            comment = 0;
        else if (!comment) {
            *dst++ = c;
            n++;
        }
    }
    *dst = 0;
    return n;
}

char *cfgToken(struct CfgTokenizer *t, char *s, const char *delim, int mode)
{
    char *start = 0;
    char c;
    char *p;
    char *last = t->cur;

    if (delim == 0)
        return 0;
    if (s == 0) {
        if (last == 0 || t->end == 0)
            return 0;
        p = last + 1;
        if (p >= t->end) {
            if (t->save != 0) {
                t->end = t->save;
                t->save = 0;
            }
            return 0;
        }
    } else {
        p = s;
        if (mode == 1)
            t->save = t->end;
        else
            t->save = 0;
        t->end = s + strlen(s);
    }
    for (c = *p; p < t->end && c != 0; c = *++p) {
        char found = 0;
        char x;
        const char *d = delim;
        while ((x = *d++) != 0) {
            if (c == x) {
                found = 1;
                break;
            }
        }
        if (start == 0) {
            if (found == 0)
                start = p;
        } else if (found == 1) {
            *p = 0;
            break;
        }
    }
    t->cur = p;
    if (start == 0) {
        t->end = t->save;
        t->save = 0;
    }
    return start;
}

char *cfgTrim(struct CfgTokenizer *t, char *s, const char *delim)
{
    char *start;
    char *end;
    char *p;
    char c;
    const char *d;
    if (delim == 0 || s == 0)
        return 0;
    p = s;
    end = p + strlen(s);
    c = *p;
    start = 0;
    while (p < end && c != 0) {
        d = delim;
        int found = 0;
        char x;
        while ((x = *d++) != 0)
            if (c == x) {
                found = 1;
                break;
            }
        if (!found) {
            start = p;
            break;
        }
        *p = 0;
        p++;
        c = *p;
    }
    if (p == end)
        return 0;
    end--;
    c = *end;
    while (end > start && c != 0) {
        d = delim;
        int found = 0;
        char x;
        while ((x = *d++) != 0)
            if (c == x) {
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
