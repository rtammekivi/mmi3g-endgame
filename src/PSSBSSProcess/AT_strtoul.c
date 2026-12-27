/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
static __inline__ int AT_isblank(char c)
{
    switch (c) {
    case '\t':
    case ' ':
        return 1;
    default:
        return 0;
    }
}

static __inline__ int AT_toUpper(int c, unsigned int lim, int mask)
{
    if ((unsigned char)(c - 'a') <= lim) {
        __asm__ ("" : "+r" (c));
        return c & mask;
    }
    return c;
}

unsigned long AT_strtoul(const char *nptr, char **endptr, unsigned int base) __asm__("FUN_08117080");

unsigned long AT_strtoul(const char *nptr, char **endptr, unsigned int base)
{
    const char *s = nptr;
    unsigned long acc = 0;
    int flags = 1;
    char c;
    unsigned int d;
    unsigned long cutoff;
    unsigned int lim;
    register unsigned long max __asm__ ("r2");
    register int mask __asm__ ("r3");

    do {
        c = *s++;
    } while (AT_isblank(c));
    if (c == '-') {
        flags |= 2;
        c = *s++;
    } else if (c == '+')
        c = *s++;
    if ((base == 1) | (base > 36)) {
        if (endptr != 0)
            *endptr = (char *)nptr;
        return 0;
    }
    if (base == 0) {
        if (c == '0') {
            if ((*s == 'x') | (*s == 'X'))
                base = 16;
            else
                base = 8;
        } else
            base = 10;
    }
    if (base == 16) {
        if (c == '0') {
            if ((*s == 'x') | (*s == 'X')) {
                s++;
                c = *s++;
            }
        }
    }
    __asm__ ("" : "=r" (max) : "0" (0xffffff));
    cutoff = max / base;
    lim = 25;
    __asm__ ("" : "=r" (mask) : "0" (~0x40), "r" (max));
    __asm__ ("" : : "X" (0));
    for (;;) {
        if ((unsigned char)(c - '0') > 9) {
            if (((unsigned char)(c - 'A') <= lim) | ((unsigned char)(c - 'a') <= lim)) {
                char u = AT_toUpper(c, lim, mask);

                d = u - 55;
            } else
                break;
        } else
            d = c - '0';
        if (d >= base)
            break;
        flags |= 8;
        if (acc < cutoff || (acc == cutoff && d <= 0xffffff % base))
            acc = acc * base + d;
        else
            flags |= 4;
        c = *s++;
    }
    s--;
    if (!(flags & 8)) {
        if (endptr != 0)
            s = nptr;
        acc = 0;
    } else if ((flags & 4) || (!(flags & 1) && (((flags & 2) && acc > 0xff800000U) || (!(flags & 2) && acc > 0x7fffffU)))) {
        if (flags & 1)
            acc = 0xffffff;
        else if (flags & 2)
            acc = 0xff800000U;
        else
            acc = 0x7fffff;
    }
    if (endptr != 0)
        *endptr = (char *)s;
    if (flags & 2)
        acc = -acc;
    return acc;
}
