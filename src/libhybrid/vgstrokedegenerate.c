typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIFixed {
    int m, e;
} VGIFixed;

typedef struct VGIRecip {
    int m;
    int r;
    int e;
} VGIRecip;

typedef struct VGIStroker {
    char pad000[0x1c];
    int active;
    int curve;
    int join;
    char pad028[0xfc - 0x28];
    int dashExp;
    char pad100[0x12c - 0x100];
    VGIPair prev;
    VGIPair cur;
    VGIPair ctl0;
    VGIPair ctl1;
    VGIPair srcStart;
    int srcFlag;
    VGIPair srcShift;
    VGIPair first;
    VGIPair end;
    char pad170[0x1a8 - 0x170];
    VGIFixed turn;
    VGIPair origin;
    char pad1b8[4];
    int flags;
    int dashLeft;
    char pad1c4[0x1fc - 0x1c4];
    int started;
    VGIPair dir;
} VGIStroker;

typedef struct VGIScaledVec {
    VGIPair v;
    int e;
} VGIScaledVec;

extern VGIScaledVec vgiScaleVec(VGIPair v);
extern VGIPair vgiNormalize(VGIPair v);
extern int vgiInvLength(VGIScaledVec v);
extern VGIFixed vgiFixedMin(VGIFixed a, VGIFixed b);
extern VGIRecip vgiRecip(unsigned x);
extern int vgiChecked(VGIStroker *c, int n);
extern int vgiSlotNext(VGIStroker *c);
extern int vgiMapPoint(VGIStroker *c, VGIPair p);
extern void vgiStrokeFlush(VGIStroker *c, int n) __asm__("FUN_0003a090");
extern void vgiStrokeStep(VGIStroker *c, VGIPair p, VGIFixed n) __asm__("FUN_0003ce70");
extern void vgiStrokeCap(VGIStroker *c, int start, int cap);
extern void vgiStrokeMove(VGIStroker *c, VGIPair a, VGIPair s, VGIPair b);
extern void vgiStrokeSegment(VGIStroker *c, VGIPair a, VGIPair s, VGIPair b);

static __inline__ VGIPair vgiPairSub(VGIPair a, VGIPair b)
{
    VGIPair r;

    r.x = a.x - b.x;
    r.y = a.y - b.y;
    return r;
}

static __inline__ VGIPair vgiScaledVecTurn(const VGIScaledVec *o)
{
    VGIPair r;

    r.x = -o->v.y;
    r.y = o->v.x;
    return r;
}

static __inline__ VGIFixed vgiFixedTwice(int m, int e)
{
    VGIFixed r;

    r.m = m;
    r.e = e * 2;
    return r;
}

static __inline__ int vgiNonNegative(int x)
{
    return x & ~(x >> 31);
}

static __inline__ int vgiShr(int a, int s)
{
    return a >> s;
}

static __inline__ int vgiMin(int a, int b)
{
    int r = b;

    if (r > a)
        r = a;
    return r;
}

static __inline__ VGIPair vgiPairBack(VGIPair p, VGIPair s, int t)
{
    VGIPair r;

    r.x = p.x - (s.x >> 14) * t;
    r.y = p.y - (s.y >> 14) * t;
    return r;
}

void vgiStrokeDegenerate(VGIStroker *c)
{
    VGIScaledVec o;
    VGIRecip k;
    VGIPair d = vgiPairSub(c->cur, c->prev);
    VGIPair step, n, p, q;

    if (d.x == 0 && d.y == 0)
        return;
    vgiStrokeFlush(c, 2);
    step = vgiPairSub(c->end, c->first);
    if (c->active == 0) {
        vgiStrokeMove(c, c->first, c->end, step);
        return;
    }
    n.x = d.x >> c->srcShift.x;
    n.y = d.y >> c->srcShift.y;
    o = vgiScaleVec(n);
    n = vgiNormalize(vgiScaledVecTurn(&o));
    if (c->started != 0) {
        VGIFixed l, m;

        l.m = o.v.x * o.v.x + o.v.y * o.v.y;
        l.e = (c->srcFlag + o.e) * 2;
        m = vgiFixedMin(l, c->turn);

        if (c->curve != 0)
            m = vgiFixedMin(m, vgiFixedTwice((c->dashLeft >> 15) * (c->dashLeft >> 15), c->dashExp - 15));
        vgiStrokeStep(c, n, m);
        c->turn = l;
    }
    p = c->first;
    c->dir = n;
    if (c->curve != 0) {
        int len = vgiInvLength(o);
        int sh = vgiMin(c->dashExp - c->srcFlag, 31);
        int pos = vgiShr(c->dashLeft, sh) + len;
        int last;

        if (vgiChecked(c, pos)) {
            k = vgiRecip(len);
            k.r <<= vgiNonNegative(k.e);
            k.e = vgiNonNegative(-k.e);
            do {
                int t = ((pos >> k.e) * k.r) >> 14;

                q = vgiPairBack(c->end, step, t);
                if ((c->flags & 1) != 0) {
                    vgiStrokeCap(c, vgiMapPoint(c, q), 1);
                    p = q;
                } else {
                    vgiStrokeSegment(c, p, q, vgiPairSub(q, p));
                    vgiStrokeCap(c, 0, 1);
                }
                last = pos;
                pos -= vgiSlotNext(c) >> sh;
            } while (vgiChecked(c, pos));
            if (c->started != 0) {
                int t = last >> 15;

                c->turn = vgiFixedTwice(t * t, c->srcFlag - 15);
            }
        }
        c->dashLeft = pos << sh;
    }
    if ((c->flags & 1) == 0)
        vgiStrokeSegment(c, p, c->end, vgiPairSub(c->end, p));
}
