typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIStroker {
    char pad000[0x1c];
    int active;
    char pad020[4];
    int join;
    char pad028[0x5c - 0x28];
    int range;
    char pad060[0x74 - 0x60];
    int capShift;
    int xx, xy, yx, yy;
    int unk88;
    int flip;
    int shift;
    int round;
    char pad098[0x160 - 0x98];
    VGIPair first;
    char pad168[0x180 - 0x168];
    int firstExp;
    int minX, minY, maxX, maxY;
    char pad194[0x1b0 - 0x194];
    VGIPair origin;
    char pad1b8[0x1f0 - 0x1b8];
    VGIPair last;
    int lastExp;
    int started;
    VGIPair dir;
    VGIPair startNormal;
    VGIPair startLeft;
    VGIPair startRight;
    int count;
    int closed;
    VGIPair point;
    VGIPair normal;
    void *chain;
} VGIStroker;

extern void vgiStrokeCap(VGIStroker *c, int start, int cap);
extern int vgiLineSplit(VGIPair *out, VGIPair a, int sa, VGIPair b, int sb, int limit, int flag) __asm__("FUN_0002eaf0");

static __inline__ int vgiStrokeTouches(VGIStroker *c, VGIPair a, VGIPair s, VGIPair b)
{
    int x = b.x;
    int mx = ~(x >> 31);
    int y = b.y;
    int my = ~(y >> 31);
    VGIPair m;
    int r;

    m.x = x & mx;
    m.y = y & my;
    r = 0;
    if (a.x + m.x >= c->minX && s.x - m.x <= c->maxX && a.y + m.y >= c->minY && s.y - m.y <= c->maxY)
        r = 1;
    return r;
}

static __inline__ int vgiStrokeContains(VGIStroker *c, VGIPair p)
{
    int r = 0;
    int lo = c->minX;
    unsigned w = c->maxX;
    unsigned x = p.x;

    x -= lo;
    w -= lo;
    if (w >= x) {
        int lo = c->minY;
        int hi = c->maxY;
        unsigned y = p.y - lo;
        unsigned h = hi - lo;

        if (h >= y)
            r = 1;
    }
    return r;
}

void vgiStrokeSegment(VGIStroker *c, VGIPair a, VGIPair s, VGIPair b)
{
    VGIPair out[2];
    int within;
    int k;

    if (!vgiStrokeTouches(c, a, s, b)) {
        vgiStrokeCap(c, 0, 0);
        return;
    }
    within = vgiStrokeContains(c, s);
    k = c->range - c->firstExp;
    if (k != 0) {
        if (vgiLineSplit(out, a, k, s, k, 0x20000000, 0) == 0) {
            vgiStrokeCap(c, 0, 0);
            return;
        }
        a = out[0];
        s = out[1];
    }
    if (c->started == 0) {
        c->startNormal.x = a.x >> c->capShift;
        c->startNormal.y = a.y >> c->capShift;
        vgiStrokeCap(c, 1, 0);
    }
    c->startNormal.x = s.x >> c->capShift;
    c->startNormal.y = s.y >> c->capShift;
    vgiStrokeCap(c, within, 0);
}
