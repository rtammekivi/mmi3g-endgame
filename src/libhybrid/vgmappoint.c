#define F(p, o) (*(int *)((char *)(p) + (o)))

static __inline__ int vgiInRange(int v, int lo, int hi)
{
    return (unsigned)(v - lo) <= (unsigned)(hi - lo);
}

int vgiMapPoint(char *c, int x, int y)
{
    register int sh __asm__("r8");
    int ok;

    {
        char *q = c + 64;
        char *b = c + 0x17c;
        register int a __asm__("r2") = F(q, 28);
        int bb = F(b, 4);

        sh = a;
        sh -= bb;
    }
    ok = 0;
    if (vgiInRange(x, F(c + 0x17c, 8), F(c + 0x17c, 16)) && vgiInRange(y, F(c + 0x17c, 12), F(c + 0x17c, 20)))
        ok = 1;
    if (!ok)
        return 0;
    {
        int k;

        F(c + 0x1fc, 12) = (x << sh) >> (k = F(c + 64, 52));
        F(c + 0x1fc, 16) = (y << sh) >> k;
    }
    return 1;
}
