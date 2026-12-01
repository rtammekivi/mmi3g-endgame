#include "hg.h"
#include "hgj.h"

char *hgStrAlloc(unsigned n, void *ctx)
{
    char *s = hgAlloc(ctx, n + 1, 0, 0, 0);

    if (s != 0)
        *s = 0;
    return s;
}

char *hgStrDup(const char *s, void *ctx)
{
    char *d = hgStrAlloc(hgStrLen(s), ctx);

    if (d != 0)
        hgStrCpy(d, s);
    return d;
}

unsigned hgStrLen(const char *s)
{
    unsigned n = 0;

    while (s[n] != 0)
        n++;
    return n;
}

void hgStrCpy(char *d, const char *s)
{
    int i;

    for (i = 0; s[i] != 0; i++)
        *d++ = s[i];
    *d = 0;
}

int hgStrAppend(char **ps, const char *s, void *ctx)
{
    unsigned a = hgStrLen(*ps);
    unsigned b = hgStrLen(s);
    char *n;

    if (b == 0)
        return 1;
    n = hgStrAlloc(a + b, ctx);
    if (n == 0)
        return 0;
    hgStrCpy(n, *ps);
    hgStrCpy(n + a, s);
    hgFree(ctx, *ps);
    *ps = n;
    return 1;
}

char *hgStrConcat(const char *a, const char *b, void *ctx)
{
    unsigned la = hgStrLen(a);
    unsigned lb = hgStrLen(b);
    char *s = hgStrAlloc(la + lb, ctx);

    if (s != 0) {
        hgStrCpy(s, a);
        hgStrCpy(s + la, b);
    }
    return s;
}

int hgCharsEqual(const jchar *a, int n, const jchar *b, int m)
{
    int i;

    if (n != m)
        return 0;
    for (i = 0; i < n; i++)
        if (a[i] != b[i])
            return 0;
    return 1;
}

int hgStrEndsWith(const char *s, const char *suffix)
{
    unsigned n = hgStrLen(s);
    unsigned m = hgStrLen(suffix);

    if (m > n)
        return 0;
    while (m != 0) {
        n--;
        m--;
        if (s[n] != suffix[m])
            return 0;
    }
    return 1;
}

void hgStrRemoveChars(char **ps, const char *chars, void *ctx)
{
    char *n = hgStrAlloc(hgStrLen(*ps), ctx);
    char *d;
    char *r;
    const char *s;
    int keep;
    int i;
    char c;

    if (n == 0)
        return;
    d = n;
    s = *ps;
    while (*s != 0) {
        keep = 1;
        c = *s++;
        for (i = 0; chars[i] != 0; i++)
            if (chars[i] == c) {
                keep = 0;
                break;
            }
        if (keep)
            *d++ = c;
    }
    *d = 0;
    r = hgStrDup(n, ctx);
    hgFree(ctx, n);
    if (r != 0) {
        hgFree(ctx, *ps);
        *ps = r;
    }
}

void hgStrReplaceChars(char *s, const char *from, const char *to)
{
    int i;
    char c;

    while (*s != 0) {
        c = *s;
        for (i = 0; from[i] != 0 && to[i] != 0; i++)
            if (from[i] == c) {
                c = to[i];
                break;
            }
        *s++ = c;
    }
}

char *hgPathNormalize(const char *path, void *ctx)
{
    char *s = hgStrDup(path, ctx);
    unsigned n;

    if (s == 0)
        return 0;
    hgStrRemoveChars(&s, "*?", ctx);
    if (s == 0)
        return 0;
    hgStrReplaceChars(s, "\\", "/");
    n = hgStrLen(s);
    if (n != 0 && s[n - 1] != '/')
        hgStrAppend(&s, "/", ctx);
    return s;
}
