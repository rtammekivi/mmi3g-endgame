void hgPutLE32(unsigned char *p, unsigned v)
{
    p[0] = v;
    p[1] = v >> 8;
    p[2] = v >> 16;
    p[3] = v >> 24;
}

int hgReadSVar(unsigned char **pp)
{
    unsigned char *p = *pp;
    unsigned b = *p++;
    int v = b & 127;
    int shift;

    if (b & 64) {
        unsigned c;

        shift = 6;
        do {
            c = *p++;
            v ^= c << shift;
            shift += 7;
        } while ((signed char)c < 0);
    }
    if ((signed char)b < 0)
        v = -v;
    *pp = p;
    return v;
}

unsigned hgGetLE32(const unsigned char *p)
{
    return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
}

static __inline__ unsigned hgMask(int n)
{
    return (1u << n) - 1;
}

unsigned hgPutBits(unsigned w, int pos, int n, unsigned v)
{
    if (n == 32)
        return v;
    return (w & ~(hgMask(n) << pos)) | ((v & hgMask(n)) << pos);
}
