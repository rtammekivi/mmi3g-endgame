static inline int toUpper(int c)
{
    if (c >= 'a' && c <= 'z')
        c ^= 0x20;
    return c;
}

int stricmp(const char *a, const char *b)
{
    int d;
    unsigned char ca, cb;
    for (;;) {
        ca = *a++;
        cb = *b++;
        ca = toUpper(ca);
        d = ca - toUpper(cb);
        if (d != 0 || ca == 0)
            break;
    }
    return d;
}

int stricmp(const unsigned char *a, const unsigned char *b)
{
    int d;
    unsigned char ca, cb;
    for (;;) {
        ca = *a++;
        cb = *b++;
        ca = toUpper(ca);
        d = ca - toUpper(cb);
        if (d != 0 || ca == 0)
            break;
    }
    return d;
}

int strnicmp(const char *a, const char *b, int n)
{
    int d = 0;
    while (n) {
        unsigned char ca = *a++;
        unsigned char cb = *b++;
        ca = toUpper(ca);
        d = ca - toUpper(cb);
        if (d != 0 || ca == 0)
            break;
        n--;
    }
    return d;
}

int strnicmp(const unsigned char *a, const unsigned char *b, int n)
{
    int d = 0;
    while (n) {
        unsigned char ca = *a++;
        unsigned char cb = *b++;
        ca = toUpper(ca);
        d = ca - toUpper(cb);
        if (d != 0 || ca == 0)
            break;
        n--;
    }
    return d;
}
