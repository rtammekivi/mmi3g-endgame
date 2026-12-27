/* cflags: -O2 -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-rerun-cse-after-loop -fweb */
static inline int toUpper(int c)
{
    if (c >= 'a' && c <= 'z')
        c ^= 0x20;
    return c;
}

int stricmp(const char *a, const char *b) __asm__("FUN_080807a4");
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

int strnicmp(const char *a, const char *b, int n) __asm__("FUN_080807ee");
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
