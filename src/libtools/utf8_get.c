int utf8_get(const char **p, unsigned *out) __asm__("FUN_0001f6a0");

int utf8_get(const char **p, unsigned *out)
{
    unsigned char mask;
    int n;
    unsigned min;
    int rc;
    unsigned c;

    *out = 0;
    if (**p >= 0) {
        mask = 127;
        n = 1;
        min = 0;
    } else if ((unsigned char)**p <= 0xdf) {
        mask = 31;
        n = 2;
        min = 0x80;
    } else if ((unsigned char)**p <= 0xef) {
        mask = 15;
        n = 3;
        min = 0x800;
    } else {
        mask = 7;
        n = 4;
        min = 0x10000;
    }
    while (n != 0) {
        n--;
        if (((unsigned char)**p & ~mask) != ((mask << 1) ^ 0xfe))
            return 1428;
        *out *= 64;
        c = mask & *(*p)++;
        mask = c;
        *out = mask + *out;
        mask = 63;
    }
    rc = 1428;
    if (*out >= min)
        rc = 0;
    return rc;
}
