typedef struct VGIEdge {
    int x;
    int slope;
    unsigned span;
    union {
        int next;
        short range[2];
    } u;
} VGIEdge;

typedef struct VGIBox {
    int x0, y0, x1, y1;
} VGIBox;

typedef struct VGIRasterJob {
    void *user;
    void *callback;
    unsigned alpha;
    int mode;
    int unk10;
    int cellCount;
    int winding;
    void *paint;
    VGIBox box;
    VGIBox clip;
    VGIEdge **cells;
    void *next;
    void *spans;
    int spanCount;
    int order;
    int cell;
    int minX;
    int maxX;
    int rows[1];
} VGIRasterJob;

typedef struct VGIRaster {
    VGIEdge *pool;
    void *(*realloc)(void *, unsigned);
    VGIEdge **cells;
    VGIEdge *edges;
} VGIRaster;

extern const unsigned vgiCoverTable[2][16] __attribute__((visibility("hidden")));

static __inline__ int vgiMin(int a, int b)
{
    if (b < a)
        a = b;
    return a;
}

static __inline__ int vgiMax(int a, int b)
{
    if (b > a)
        a = b;
    return a;
}

static __inline__ unsigned vgiAddBytes(unsigned a, unsigned b, unsigned m)
{
    unsigned s = (a ^ b) & ~m;

    return ((a & m) + (b & m)) ^ s;
}

static __inline__ int vgiSubBottom(int y, int top)
{
    if (y <= top + 15)
        return y & 15;
    return 16;
}

static __inline__ int vgiEdgeSign(const VGIEdge *e)
{
    if ((int)e->span < 0)
        return -1;
    return 1;
}

static __inline__ int vgiCoverAny(const unsigned *c)
{
    return (c[0] | c[1] | c[2] | c[3]) != 0;
}

int vgiRasterCoverage(VGIRaster *r, VGIRasterJob *j, unsigned *cover, int count, int y)
{
    VGIEdge **list;
    VGIEdge **end;
    register VGIEdge *edges __asm__ ("r7");
    int i;
    int minX;
    int maxX;
    VGIEdge **in;
    VGIEdge **out;
    int top;
    unsigned m;

    if (count != 0)
        m = 0x7f7f7f7f;
    list = j->cells;
    end = list + count;
    edges = r->edges;
    i = j->rows[y];
    if (i != -1) {
        do {
            VGIEdge *e = &edges[i];

            *end++ = e;
            i = e->u.next;
            if (e->span >> 30 & 1) {
                int x = e->x >> 1 >> 14;

                e->u.range[0] = x;
                e->u.range[1] = x;
            }
        } while (i != -1);
        j->rows[y] = -1;
    }
    minX = j->box.x1;
    maxX = j->box.x0;
    in = list;
    out = list;
    if (in != end) {
        top = y << 4;
        do {
            VGIEdge *e = *in++;
            int y0 = e->span & 0x7fff;
            int y1 = (e->span >> 15 & 0x7fff) + 1;
            int slope;
            int x0;
            int x1;

            if (e->span >> 30 & 1) {
                register int t __asm__ ("r0") = top;

                if (y1 > t)
                    *out++ = e;
                continue;
            }
            {
                register int t __asm__ ("r1") = top;

                if (y1 < t)
                    continue;
            }
            slope = e->slope >> 1;
            x1 = (e->x >> 1) + ((y - (y0 >> 4)) << 4) * slope;
            x0 = x1;
            if (j->mode == 0) {
                int w = vgiEdgeSign(e);

                if (y0 >> 4 == y && (e->slope & 1))
                    ;
                else if (y1 >> 4 == y && (e->x & 1))
                    w = -w;
                else
                    w = 0;
                if (w != 0) {
                    unsigned c = cover[3];
                    unsigned hi = (c >> 24) + w;

                    cover[3] = (c & 0xffffff) | hi << 24;
                }
            } else {
                unsigned mask = 0;
                unsigned dir = e->span >> 31;
                int s = y0 >= top;
                register int mask4 __asm__ ("r0");
                int a;
                int b;

                a = y0;
                a &= -s;
                mask4 = 15;
                __asm__ ("" : "+r" (mask4));
                a &= mask4;
                b = vgiSubBottom(y1, top);

                x0 += a * slope;
                x1 += (b - 1) * slope;
                if ((e->slope & 1) && y0 >> 4 == y) {
                    dir ^= 1;
                    mask = 0xffff << a & 0xffff;
                }
                if ((e->x & 1) && y1 >> 4 == y)
                    mask = 0xffff << b & 0xffff;
                if (mask != 0) {
                    const unsigned (*t)[1] = (const unsigned (*)[1])vgiCoverTable + dir * 16;

                    cover[0] = vgiAddBytes(cover[0], t[mask & 15][0], m);
                    cover[1] = vgiAddBytes(cover[1], t[mask >> 4 & 15][0], m);
                    cover[2] = vgiAddBytes(cover[2], t[mask >> 8 & 15][0], m);
                    cover[3] = vgiAddBytes(cover[3], t[mask >> 12][0], m);
                }
                if (y0 == y1)
                    continue;
                if (x0 > x1) {
                    int t = x0;

                    x0 = x1;
                    x1 = t;
                }
            }
            if (y1 > top) {
                x0 >>= 14;
                x1 >>= 14;
                minX = vgiMin(minX, x0);
                maxX = vgiMax(maxX, x1 + 1);
                e->u.range[0] = x0;
                e->u.range[1] = x1;
                *out++ = e;
            }
        } while (in != end);
    }
    j->winding = cover[3] >> 24;
    if (vgiCoverAny(cover))
        minX = j->box.x0;
    if (j->box.x1 == j->clip.x1)
        maxX = j->box.x1;
    j->minX = minX;
    j->maxX = maxX;
    return out - list;
}
