unsigned hgUnitToByte(int x0)
{
    unsigned x = x0;
    unsigned e;
    unsigned m;

    if (x0 <= 0x3affffff)
        return 0;
    if (x > 0x3f7fffff)
        return 255;
    e = (x + x) >> 24;
    m = x & 0x7fffff;
    x = m | 0x800000;
    x = (x << 8) - x;
    x <<= e - 126;
    x += 0x804189;
    return x >> 24;
}
