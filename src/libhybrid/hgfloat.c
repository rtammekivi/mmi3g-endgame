int hgFloatToInt(unsigned x)
{
    int m = (int)(((x << 8) | 0x80000000) >> 1);
    int e = 0x9d - ((x + x) >> 24);
    int s;

    if (e > 31)
        e = 31;
    m = m >> e;
    s = (int)x >> 31;
    m += s;
    if (e < 0)
        m = 0x7fffffff;
    return m ^ ((int)x >> 31);
}
