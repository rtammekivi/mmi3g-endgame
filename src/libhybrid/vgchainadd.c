#include "vgi.h"

typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGISpan {
    short x0, y0, x1, y1;
} VGISpan;

typedef struct VGISpanBlock {
    struct VGISpanBlock *next;
    int count;
    VGISpan *spans;
} VGISpanBlock;

typedef struct VGISpanList {
    int unk00[3];
    VGISpanBlock *head;
    int blocks;
    int failed;
} VGISpanList;

void vgiChainAdd(VGISpanList *l, VGIPair a, VGIPair b)
{
    VGISpanBlock *k, *h;
    VGISpan *s;
    int i;

    if (a.x == b.x && a.y == b.y)
        return;
    if (l->head == 0 || l->head->count > 509) {
        k = 0;
        if (l->blocks <= 127)
            k = vgiAllocTagged(VGI_QUEUE_TAG, 4096);
        if (k == 0) {
            l->failed = 1;
            return;
        }
        k->next = l->head;
        k->count = 0;
        k->spans = (VGISpan *)(k + 1);
        l->head = k;
        l->blocks++;
    }
    h = l->head;
    i = h->count;
    s = &h->spans[i];
    h->count = i + 1;
    s->x0 = a.x;
    s->y0 = a.y;
    s->x1 = b.x;
    s->y1 = b.y;
}

extern int vgiLineSplit(VGIPair *out, VGIPair a, int sa, VGIPair b, int sb, int limit, int flag) __asm__("FUN_0002eaf0");

static __inline__ int vgiClampShift(int v)
{
    int m = 31;

    v &= -(v >= 0);
    if (v > m)
        v = m;
    return v;
}

static __inline__ VGIPair vgiPairMake(int x, int y)
{
    VGIPair r;

    r.x = x;
    r.y = y;
    return r;
}

static __inline__ VGIPair vgiPairShr(VGIPair v, int s)
{
    VGIPair r;
    int m = 31;

    if (m > s)
        m = s;
    r.x = v.x >> m;
    r.y = v.y >> m;
    return r;
}

static __inline__ VGIPair vgiPairBias(VGIPair v, int d)
{
    VGIPair r;

    r.x = v.x - d;
    r.y = v.y - d;
    return r;
}

static __inline__ int vgiPairBits(VGIPair v)
{
    return ((v.x >> 31) ^ v.x) | ((v.y >> 31) ^ v.y);
}

void vgiChainLine(VGISpanList *l, VGIPair a, int ea, VGIPair b, int eb)
{
    VGIPair pts[4];
    VGIPair s, v, sh;
    int k = 4;
    int limit = 0x8000;
    int ha, hb, i, x, y;

    if (a.x == b.x && (a.y == b.y) & (ea == eb))
        return;
    s.x = k - ea;
    s.y = k - eb;
    v = s;
    x = vgiClampShift(v.x);
    y = vgiClampShift(v.y);
    sh = vgiPairMake(x, y);
    if (v.x < 0)
        a = vgiPairShr(a, -v.x);
    if (v.y < 0)
        b = vgiPairShr(b, -v.y);
    ha = (0x400 << k) >> sh.x;
    hb = (0x400 << k) >> sh.y;
    a = vgiPairBias(a, ha);
    b = vgiPairBias(b, hb);
    if (vgiPairBits(a) < limit >> sh.x && vgiPairBits(b) < limit >> sh.y) {
        VGIPair p, q;

        p.x = a.x << sh.x;
        p.y = a.y << sh.x;
        q.x = b.x << sh.y;
        q.y = b.y << sh.y;
        vgiChainAdd(l, p, q);
    } else {
        i = vgiLineSplit(pts, a, sh.x, b, sh.y, limit - 1, 1) - 2;
        for (; i >= 0; i--)
            vgiChainAdd(l, pts[i], pts[i + 1]);
    }
}
