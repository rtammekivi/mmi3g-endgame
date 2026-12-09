unsigned hgFloatClean(unsigned x)
{
    unsigned a = x & 0x7fffffff;
    unsigned inf;

    if (a <= 0x7fffff)
        return 0;
    inf = 0x7f800000;
    if (a <= inf)
        return x;
    return (0x80000000 & x) | inf;
}

unsigned hgFloatCleanFinite(unsigned x)
{
    unsigned a = x & 0x7fffffff;
    unsigned max;

    if (a <= 0x7fffff)
        return 0;
    max = 0x7f7fffff;
    if (a <= max)
        return x;
    return (0x80000000 & x) | max;
}
