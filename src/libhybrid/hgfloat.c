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

int vgiFtoi(unsigned x)
{
    int m = (int)(((x << 8) | 0x80000000u) >> 1);
    unsigned t;
    int e;
    int s;

    if (x > 0x80000000u)
        m = -m;
    t = x;
    t += t;
    t >>= 24;
    e = (int)t - 126;
    s = m >> 31;
    if (((unsigned)m << e) != 0)
        m -= s;
    e &= -(e >= 0);
    e = 31 - e;
    m >>= e;
    if (e < 0)
        m = s ^ 0x7fffffff;
    return m;
}

int vgiFtoiCeil(int x)
{
    int m = (int)(((x << 8) | 0x80000000u) >> 1);
    unsigned t;
    int e;
    int s;

    if (x > 0)
        m = -m;
    t = x;
    t += t;
    t >>= 24;
    e = (int)t - 126;
    s = m >> 31;
    if (((unsigned)m << e) != 0)
        m -= s;
    e &= -(e >= 0);
    e = 31 - e;
    m >>= e;
    m = -m;
    if (e < 0)
        m = s ^ 0x80000000u;
    return m;
}

unsigned hgFloatScale(unsigned x, int n)
{
    unsigned t = x;
    unsigned e;
    t += t;
    t >>= 24;
    e = t;
    e--;
    if (e <= 0xfd) {
        e += n;
        if (e > 0xfd)
            x = (x | 0x7fffffff) & ~(((int)e >> 31) | 0x800000);
        else
            x += n << 23;
    }
    return x;
}
