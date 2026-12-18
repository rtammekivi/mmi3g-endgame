extern int hgTrigReduce(int x) __asm__("FUN_000429ec");
extern int hgSinCore(int x) __asm__("FUN_000427d0");
extern int hgCosCore(int x) __asm__("FUN_000428d4");

unsigned hgIntToFloat(int x)
{
    unsigned r = x & 0x80000000u;
    int s;
    unsigned t;
    unsigned a;
    unsigned v;
    unsigned m;
    int n;
    int sh;

    s = x >> 31;
    t = s ^ x;
    a = t - s;
    v = a;
    n = 0;
    if (v <= 0xffff)
        n = 16;
    else
        v >>= 16;
    if (v <= 0xff)
        n += 8;
    else
        v >>= 8;
    if (v <= 15)
        n += 4;
    else
        v >>= 4;
    if (v <= 3)
        n += 2;
    else
        v >>= 2;
    n += 2 >> v;
    sh = 8 - n;
    m = a;
    if (sh < 0)
        m <<= -sh;
    else
        m = a >> sh;
    return r | ((sh + 121) << 23) | (m & 0x7fffff);
}

int hgSin(int x)
{
    if ((unsigned)(x & 0x7fffffff) > 0x3a000000)
        return hgIntToFloat(hgSinCore(hgTrigReduce(x)));
    return x;
}

int hgCos(int x)
{
    return hgIntToFloat(hgCosCore(hgTrigReduce(x)));
}
