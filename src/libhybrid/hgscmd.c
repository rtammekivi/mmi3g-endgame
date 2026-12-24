#include "hgsdata.h"

int hgsCmd05(const int *src, unsigned n, int a)
{
    int *t = pthread_getspecific(hgsKey);
    int len = n * 4 + 8;
    int *m;
    unsigned i;
    int j;

    if (n == 0)
        len = 12;
    if (src == 0 && n != 0)
        return 6;
    m = malloc(len);
    if (m == 0)
        return 6;
    m[0] = a;
    m[1] = n;
    j = 0;
    for (i = 0; i < n; i++) {
        m[j + 2] = src[j];
        j++;
    }
    if (t == 0 || *t == -1) {
        free(m);
        return 4;
    }
    if (hgsSend(*t, 0x800c0505, m, len) == 0) {
        free(m);
        return 3;
    }
    free(m);
    return 0;
}

int hgsCmd01(int a)
{
    int *t = pthread_getspecific(hgsKey);

    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0x80040501, &a, 4) == 0)
        return 3;
    return 0;
}

int hgsCmd02(int a, int b, int c)
{
    int m[3];
    int *t;

    t = pthread_getspecific(hgsKey);
    m[0] = a;
    m[1] = b;
    m[2] = c;
    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0x800c0502, m, 12) == 0)
        return 3;
    return 0;
}

int hgfSurfaceInfo(int a, int *out)
{
    int m[4];
    int *t;

    t = pthread_getspecific(hgsKey);
    m[0] = a;
    m[1] = -1;
    m[2] = -1;
    m[3] = -1;
    if (out == 0)
        return 6;
    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0xc0100503, m, 16) == 0)
        return 3;
    out[0] = m[1];
    out[1] = m[2];
    out[2] = m[3];
    return 0;
}

int hgfSurfaceSync(int a)
{
    int *t = pthread_getspecific(hgsKey);

    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0x80040504, &a, 4) == 0)
        return 3;
    return 0;
}

int hgsCmd07(int a)
{
    int *t = pthread_getspecific(hgsKey);

    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0x80040507, &a, 4) == 0)
        return 3;
    return 0;
}

int hgsCmd08(int a)
{
    int *t = pthread_getspecific(hgsKey);

    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0x80040508, &a, 4) == 0)
        return 3;
    return 0;
}

int hgsCmd09(int a, unsigned b, int c)
{
    int m[3];
    int *t;

    t = pthread_getspecific(hgsKey);
    if (b > 0xff)
        b = 0xff;
    m[0] = a;
    m[1] = b;
    m[2] = c;
    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0x800c0509, m, 12) == 0)
        return 3;
    return 0;
}

int hgsCmd0a(int a, int b, int c, int d, int e, int f)
{
    int m[6];
    int *t;

    t = pthread_getspecific(hgsKey);
    m[0] = a;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[4] = e;
    m[5] = f;
    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0x8018050a, m, 24) == 0)
        return 3;
    return 0;
}

int hgsCmd0b(int a, int b, int c, int d, int e)
{
    int m[5];
    int *t;

    t = pthread_getspecific(hgsKey);
    m[0] = a;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[4] = e;
    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0x8014050b, m, 20) == 0)
        return 3;
    return 0;
}

int hgsCmd0c(int a, int *out)
{
    int m[3];
    int *t;

    t = pthread_getspecific(hgsKey);
    m[0] = a;
    m[1] = -1;
    m[2] = -1;
    if (out == 0)
        return 6;
    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0xc00c050c, m, 12) == 0)
        return 3;
    out[0] = m[1];
    out[1] = m[2];
    return 0;
}

int hgsCmd0d(int a, const char *s)
{
    int *t;
    int *p;
    int len;

    t = pthread_getspecific(hgsKey);
    if (s == 0)
        return 6;
    if (t == 0 || *t == -1)
        return 4;
    len = strlen(s) + 8;
    p = malloc(len);
    if (p == 0)
        return 6;
    p[0] = a;
    strcpy((char *)(p + 1), s);
    if (hgsSend(*t, 0x8008050d, p, len) == 0) {
        free(p);
        return 3;
    }
    free(p);
    return 0;
}

int hgsCmd0e(int a, int b, int c, int d, int e)
{
    int m[5];
    int *t;

    t = pthread_getspecific(hgsKey);
    m[0] = a;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[4] = e;
    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0x8014050e, m, 20) == 0)
        return 3;
    return 0;
}

int hgsCmd0f(int a)
{
    int *t = pthread_getspecific(hgsKey);

    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0x8004050f, &a, 4) == 0)
        return 3;
    return 0;
}

int hgsCmd10(int a, int b, int c, int d)
{
    int m[4];
    int *t;

    t = pthread_getspecific(hgsKey);
    m[0] = a;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0x80100510, m, 16) == 0)
        return 3;
    return 0;
}

int hgsCmd11(int a, int b)
{
    int m[3];
    int *t;

    t = pthread_getspecific(hgsKey);
    m[0] = b;
    m[1] = a;
    m[2] = 0;
    if (t == 0 || *t == -1)
        return 4;
    if (hgsSend(*t, 0xc00c0511, m, 12) == 0)
        return 3;
    if (m[2] == 0)
        return 9;
    return 0;
}
