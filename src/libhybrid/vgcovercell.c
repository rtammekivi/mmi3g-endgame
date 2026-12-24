typedef struct VGIEdge {
    int x;
    int slope;
    unsigned span;
    int next;
} VGIEdge;

extern const unsigned vgiCoverTable[2][16] __asm__("d_00049b40") __attribute__((visibility("hidden")));

static __inline__ unsigned vgiAddBytes(unsigned a, unsigned b)
{
    unsigned m = 0x7f7f7f7fu;
    unsigned hi = (a ^ b) & ~m;

    return ((a & m) + (b & m)) ^ hi;
}

static __inline__ void vgiCoverAdd(unsigned *d, unsigned mask, unsigned dir)
{
    const unsigned *t = vgiCoverTable[dir];

    d[0] = vgiAddBytes(d[0], t[mask & 15]);
    d[1] = vgiAddBytes(d[1], t[(mask >> 4) & 15]);
    d[2] = vgiAddBytes(d[2], t[(mask >> 8) & 15]);
    d[3] = vgiAddBytes(d[3], t[mask >> 12]);
}

#define VGI_STEP(n, bit)        \
    case n:                     \
        if (xbc <= 0x3fffu)     \
            bits |= bit;        \
        xbc -= step;

void vgiCoverCell(unsigned *d0, unsigned *d1, const VGIEdge *e, int cellX, int cellY, int sample)
{
    unsigned f = e->span;
    unsigned y0 = f & 0x7fffu;
    unsigned y1;
    int slope;
    int x0;
    int x;
    unsigned xa;
    unsigned xb;
    int cy;

    f = (f >> 15) & 0x7fffu;
    y1 = f + 1u;
    slope = e->slope >> 1;
    x0 = (e->x >> 1) + ((cellY - (int)(y0 >> 4)) << 4) * slope;
    x = x0 - (cellX << 14);
    xa = x;
    xb = x;
    cy = cellY << 4;
    if ((int)y0 < cy) {
        y0 = 0;
    } else {
        y0 &= 15;
        xa += (int)y0 * slope;
    }
    if ((int)y1 > cy + 15)
        y1 = 16;
    else
        y1 &= 15;
    {
        int dx = (int)(y1 - 1) * slope;
        unsigned y0c = y0;
        unsigned xbc = xb + dx;
        int step = slope;
        int n = y1 - y0c;

        cy = (int)(((1u << n) - 1u) << y0c);
        if (__builtin_expect((xa | xbc) > 0x3fffu, 1)) {
            unsigned bits = 0;

            switch (n) {
            VGI_STEP(16, 0x8000u)
            VGI_STEP(15, 0x4000u)
            VGI_STEP(14, 0x2000u)
            VGI_STEP(13, 0x1000u)
            VGI_STEP(12, 0x0800u)
            VGI_STEP(11, 0x0400u)
            VGI_STEP(10, 0x0200u)
            VGI_STEP(9, 0x0100u)
            VGI_STEP(8, 0x0080u)
            VGI_STEP(7, 0x0040u)
            VGI_STEP(6, 0x0020u)
            VGI_STEP(5, 0x0010u)
            VGI_STEP(4, 0x0008u)
            VGI_STEP(3, 0x0004u)
            VGI_STEP(2, 0x0002u)
            default:
                bits |= (xbc <= 0x3fffu);
                break;
            }
            cy &= (int)(bits << y0c);
        }
    }
    if (__builtin_expect(cy != 0, 1)) {
        vgiCoverAdd(d0, (unsigned)cy, e->span >> 31);
        if (sample != 0) {
            int s = x;
            unsigned q;
            unsigned m2;

            q = (unsigned)(s - 0x1e00) >> 31;
            s += slope;
            q |= ((unsigned)(s - 0x0e00) >> 31) << 1;
            s += slope;
            q |= ((unsigned)(s - 0x2a00) >> 31) << 2;
            s += slope;
            q |= ((unsigned)(s - 0x3e00) >> 31) << 3;
            s += slope;
            q |= ((unsigned)(s - 0x1600) >> 31) << 4;
            s += slope;
            q |= ((unsigned)(s - 0x3a00) >> 31) << 5;
            s += slope;
            q |= ((unsigned)(s - 0x2e00) >> 31) << 6;
            s += slope;
            q |= ((unsigned)(s - 0x0600) >> 31) << 7;
            s += slope;
            q |= ((unsigned)(s - 0x2200) >> 31) << 8;
            s += slope;
            q |= ((unsigned)(s - 0x1200) >> 31) << 9;
            s += slope;
            q |= ((unsigned)(s - 0x3600) >> 31) << 10;
            s += slope;
            q |= ((unsigned)(s - 0x0200) >> 31) << 11;
            s += slope;
            q |= ((unsigned)(s - 0x0a00) >> 31) << 12;
            s += slope;
            q |= ((unsigned)(s - 0x2600) >> 31) << 13;
            s += slope;
            q |= ((unsigned)(s - 0x3200) >> 31) << 14;
            s += slope;
            q |= ((unsigned)(s - 0x1a00) >> 31) << 15;
            m2 = q & (unsigned)cy;
            if (m2 != 0)
                vgiCoverAdd(d1, m2, e->span >> 31);
        }
    }
}
