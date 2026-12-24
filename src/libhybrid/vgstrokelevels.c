typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef union HGFloatBits {
    float f;
    unsigned i;
} HGFloatBits;

typedef struct VGIStroker {
    char pad000[0x1c];
    int active;
    char pad020[0xfc - 0x20];
    int maxShift;
    char pad100[0x10c - 0x100];
    VGIVec points[4];
    VGIPair fixed[4];
    VGIPair srcStart;
    int srcFlag;
    VGIPair srcShift;
} VGIStroker;

extern int hgBitsToFixed(unsigned x, int shift);

static __inline__ int vgiMin(int a, int b)
{
    if (b > a)
        b = a;
    return b;
}

static __inline__ int vgiMax(int a, int b)
{
    if (b < a)
        b = a;
    return b;
}

static __inline__ unsigned hgBits(float v)
{
    HGFloatBits u;

    u.f = v;
    return u.i;
}

static __inline__ int hgFloatToFixed(float v, int shift)
{
    return hgBitsToFixed(hgBits(v), shift);
}

static __inline__ int hgExponent(float v)
{
    return (hgBits(v) >> 23 & 0xff) - 127;
}

void vgiStrokeLevels(VGIStroker *c, int n)
{
    VGIPair e;
    int i;

    e.x = hgExponent(c->points[0].x);
    e.y = hgExponent(c->points[0].y);

    for (i = n - 1; i > 0; i--) {
        e.x = vgiMax(e.x, hgExponent(c->points[i].x));
        e.y = vgiMax(e.y, hgExponent(c->points[i].y));
    }
    c->srcStart.x = vgiMin(26 - e.x, c->maxShift);
    c->srcStart.y = vgiMin(26 - e.y, c->maxShift);
    for (i = n - 1; i >= 0; i--) {
        c->fixed[i].x = hgFloatToFixed(c->points[i].x, c->srcStart.x);
        c->fixed[i].y = hgFloatToFixed(c->points[i].y, c->srcStart.y);
    }
    if (c->active) {
        c->srcFlag = vgiMin(c->srcStart.x, c->srcStart.y);
        c->srcShift.x = vgiMin(c->srcStart.x - c->srcFlag, 31);
        c->srcShift.y = vgiMin(c->srcStart.y - c->srcFlag, 31);
    }
}
