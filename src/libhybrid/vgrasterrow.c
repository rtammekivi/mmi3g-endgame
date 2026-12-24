#define HG_INLINE __inline__ __attribute__((always_inline))
#define VGI_SWAP(T, a, b) { T t = a; a = b; b = t; }

typedef struct VGIEdge {
    int x;
    int slope;
    unsigned span;
    short left;
    short right;
} VGIEdge;

typedef struct VGICover {
    unsigned w[4];
} VGICover;

typedef struct VGIRasterJob {
    void *user;
    void *callback;
    unsigned windingMask;
    int mode;
    int unk10;
    int cellCount;
    int winding;
    int opaque;
    int box[4];
    int clip[4];
    VGIEdge **cells;
    struct VGIRasterJob *next;
    unsigned *spans;
    int spanCount;
    int order;
    int cell;
    int left;
    int right;
} VGIRasterJob;

typedef struct VGIRaster {
    int pad[0x394 / 4];
    unsigned mask[64];
} VGIRaster;

extern int vgiRasterCoverage(VGIRaster *r, VGIRasterJob *j, unsigned *cover, int n, int y) __asm__("FUN_0003eb24") __attribute__((visibility("hidden")));
extern void vgiCoverCell(unsigned *d0, unsigned *d1, const VGIEdge *e, int cellX, int cellY, int sample);

static HG_INLINE int vgiMax(int a, int b)
{
    if (b > a)
        a = b;
    return a;
}

static HG_INLINE int vgiLeadingZeros(unsigned x)
{
    int n = 0;

    if (x <= 0xffffu)
        n = 16;
    else
        x >>= 16;
    if (x <= 0xffu)
        n += 8;
    else
        x >>= 8;
    if (x <= 0xfu)
        n += 4;
    else
        x >>= 4;
    if (x <= 3u)
        n += 2;
    else
        x >>= 2;
    n += 2 >> x;
    return n;
}

static HG_INLINE int vgiTrailingZeros(unsigned x)
{
    return 32 - vgiLeadingZeros(~x & (x - 1));
}

static HG_INLINE unsigned vgiLowMask(int n)
{
    return (1 << n) - 1;
}

static HG_INLINE int vgiBitRun(const unsigned *p, int x, int n, int value)
{
    int b = x & 31;
    unsigned inv = -value;
    int len = 0;

    p += x >> 5;
    if (b != 0) {
        unsigned w = *p++;
        int e = b + n;

        if (e <= 31) {
            unsigned m = vgiLowMask(e);

            w &= m;
            w |= ~(m | inv);
        }
        w >>= b;
        b = 32 - b;
        w |= ~(vgiLowMask(b) | inv);
        len = vgiTrailingZeros(w ^ inv);
        if (len != b)
            return len;
        n -= b;
    }
    while (n > 31) {
        unsigned w = *p++;

        w ^= inv;
        if (w != 0)
            return len + vgiTrailingZeros(w);
        len += 32;
        n -= 32;
    }
    if (n != 0) {
        unsigned m = vgiLowMask(n);
        unsigned w = *p;

        w &= m;

        w ^= inv;
        w |= ~(m | inv);
        len += vgiTrailingZeros(w);
    }
    return len;
}

static HG_INLINE void vgiBitSet(unsigned *p, int x, int n)
{
    int b = x & 31;

    p += x >> 5;
    if (b != 0) {
        unsigned m = -(1 << b);
        int e = b + n;

        if (e <= 31) {
            *p |= vgiLowMask(e) & m;
            return;
        }
        *p++ |= m;
        n -= 32 - b;
    }
    while (n > 31) {
        *p++ = -1;
        n -= 32;
    }
    if (n != 0)
        *p |= vgiLowMask(n);
}

static HG_INLINE int vgiEdgeLeft(const VGIEdge *e)
{
    return e->left;
}

static HG_INLINE int vgiEdgeRight(const VGIEdge *e)
{
    return e->right;
}

static HG_INLINE int vgiMedian(VGIEdge **a, int x, int y, int z)
{
    if (vgiEdgeLeft(a[x]) > vgiEdgeLeft(a[z]))
        VGI_SWAP(int, x, z);
    if (vgiEdgeLeft(a[x]) > vgiEdgeLeft(a[y]))
        VGI_SWAP(int, x, y);
    if (vgiEdgeLeft(a[y]) > vgiEdgeLeft(a[z]))
        VGI_SWAP(int, y, z);
    return y;
}

static HG_INLINE void vgiEdgeInsertSort(VGIEdge **a, int n)
{
    int i;

    for (i = 1; i < n; i++) {
        VGIEdge *e = a[i];
        int key = e->left;

        if (a[i - 1]->left > key) {
            int k = i;

            do {
                a[k] = a[k - 1];
                k--;
            } while (k != 0 && a[k - 1]->left > key);
            a[k] = e;
        }
    }
}

static HG_INLINE void vgiCoverAddByte(unsigned *cover, int i, int up)
{
    int shift = (i & 3) * 8;
    unsigned *p = &cover[i >> 2];
    int d = up ? 1 : -1;
    unsigned b = ((*p >> shift) + d) & 0xff;

    *p = (*p & ~(0xff << shift)) | (b << shift);
}

static HG_INLINE int vgiCoverCount(const VGICover *c, unsigned mask)
{
    unsigned a = c->w[0];
    unsigned b = c->w[1];
    unsigned d = c->w[2];
    unsigned e = c->w[3];

    if (mask == 255) {
        a |= a >> 4;
        a |= a >> 2;
        a |= a >> 1;
        b |= b >> 4;
        b |= b >> 2;
        b |= b >> 1;
        d |= d >> 4;
        d |= d >> 2;
        d |= d >> 1;
        e |= e >> 4;
        e |= e >> 2;
        e |= e >> 1;
    }
    a &= 0x01010101;
    b &= 0x01010101;
    d &= 0x01010101;
    e &= 0x01010101;
    a += b;
    a += d;
    a += e;
    return (a + (a >> 8) + (a >> 16) + (a >> 24)) & 0xff;
}

static HG_INLINE int vgiCoverSpan(VGICover *cover, const VGIRasterJob *j, VGIEdge **e, int n, int sample, int x, int y)
{
    if (j->mode == 0) {
        int i;

        for (i = n - 1; i >= 0; i--)
            vgiCoverAddByte(cover->w, 15, e[i]->span >> 31);
        if (!sample)
            return 0;
        return (cover->w[3] >> 24) & j->windingMask ? 255 : 0;
    } else {
        VGICover c;
        int i;

        c = *cover;
        for (i = n - 1; i >= 0; i--) {
            const VGIEdge *q = e[i];

            vgiCoverCell(cover->w, c.w, q, x, y, sample);
        }
        if (!sample)
            return 0;
        return vgiCoverCount(&c, j->windingMask) * 255 >> 4;
    }
}

static HG_INLINE void vgiSpanAdd(VGIRasterJob *j, int x, int n, int cover)
{
    j->spans[j->spanCount++] = x << 20 | (n - 1) << 8 | cover;
}

static HG_INLINE void vgiSpanEmit(VGIRaster *r, VGIRasterJob *j, int cover, int x, int n)
{
    unsigned *mask = r->mask;
    unsigned *w = &mask[x >> 5];
    int b = x & 31;
    unsigned v = *w >> b;
    int bit = v & 1;
    int solid = j->opaque != 0 & cover == 255;

    if (n == 1) {
        if (!bit) {
            vgiSpanAdd(j, x, 1, cover);
            *w |= solid << b;
        }
    } else {
        int p = x;
        int end = x + n;
        int any = 0;

        do {
            int run = vgiBitRun(mask, p, end - p, bit);

            if (!bit) {
                vgiSpanAdd(j, p, run, cover);
                any = solid;
            }
            bit ^= 1;
            p += run;
        } while (p < end);
        if (any)
            vgiBitSet(r->mask, x, end - x);
    }
}

static HG_INLINE void vgiCoverFill(VGICover *c, int winding)
{
    unsigned w = winding & 0xff;

    w |= w << 8;
    w |= w << 16;
    c->w[0] = w;
    c->w[1] = w;
    c->w[2] = w;
    c->w[3] = w;
}

int vgiRasterRow(VGIRaster *r, VGIRasterJob *j, int n, int y)
{
    VGICover cover;
    int stack[64];
    VGIEdge **edges;
    int left, width;

    vgiCoverFill(&cover, j->winding);
    n = vgiRasterCoverage(r, j, cover.w, n, y);
    if (n == 0)
        return 0;
    left = j->left;
    width = j->right - left;
    if (width <= 0 || vgiBitRun(r->mask, left, width, 1) == width)
        return n;
    edges = j->cells;
    {
        VGIEdge **a = edges;
        int *sp = stack + 2;
        int cutoff = 15;

        if (n > 1) {
            stack[0] = 0;
            stack[1] = n;
            while (sp != stack) {
                int lo, hi, i, key, l, h, pivot;

                sp -= 2;
                lo = sp[0];
                hi = sp[1];
                key = a[lo]->left;
                for (i = lo + 1; i < hi; i++) {
                    int v = a[i]->left;

                    if (v < key)
                        break;
                    key = v;
                }
                if (i == hi)
                    continue;
                if (hi - lo <= cutoff || sp - stack > 59) {
                    vgiEdgeInsertSort(a + lo, hi - lo);
                    continue;
                }
                VGI_SWAP(VGIEdge *, a[hi - 1], a[vgiMedian(a, lo, (hi + lo) >> 1, hi - 2)]);
                pivot = a[hi - 1]->left;
                l = lo - 1;
                h = hi - 1;
                while (l < h) {
                    do
                        l++;
                    while (a[l]->left < pivot);
                    do
                        h--;
                    while (a[h]->left > pivot);
                    VGI_SWAP(VGIEdge *, a[l], a[h]);
                }
                {
                    VGIEdge *t = a[h];

                    a[h] = a[l];
                    a[l] = a[hi - 1];
                    a[hi - 1] = t;
                }
                sp[0] = lo;
                sp[1] = l;
                sp[2] = l + 1;
                sp[3] = hi;
                sp += 4;
            }
        }
    }
    {
        int start, right, active, winding, value, last;
        int x, i;

        start = j->clip[0];
        right = j->clip[2];
        active = 0;
        winding = 0;
        value = 0;
        x = start;
        for (;;) {
            for (i = active; i < n; i++) {
                VGIEdge *e = edges[i];
                int flag;

                if (e->left > x)
                    break;
                flag = -((e->span >> 30) & 1);
                if (vgiEdgeRight(e) < x || flag) {
                    winding += ((e->span >> 31) * 2 - 1) & flag;
                    VGI_SWAP(VGIEdge *, edges[i], edges[active]);
                    active++;
                }
            }
            last = value;
            value = 0;
            if (x < right)
                value = vgiCoverSpan(&cover, j, edges + active, i - active, winding != 0, x, y);
            if (last != value) {
                if (last != 0)
                    vgiSpanEmit(r, j, last, start, x - start);
                start = x;
            }
            if (x == right)
                break;
            if (active == n) {
                if (value == 0)
                    break;
                x = right;
            } else {
                x = vgiMax(x + 1, edges[active]->left);
            }
        }
    }
    return n;
}
