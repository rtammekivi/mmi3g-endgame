typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef struct VGIColor14 {
    unsigned short r, g, b, a;
} VGIColor14;

typedef union VGIFloatBits {
    float f;
    int i;
} VGIFloatBits;

typedef struct VGIRampState {
    char unk000[0x98];
    int source;
    int filter;
    int mode;
    int unk0a4;
    char unk0a8[0xbc - 0xa8];
    const VGIColor14 *ramp;
    int level;
    char unk0c4[0x2b4 - 0xc4];
    VGIColor14 color;
    char unk2bc[0x2f0 - 0x2bc];
    float dx;
    float dy;
    float offset;
    int texels;
} VGIRampState;

static __inline__ int hgLessEqual(float a, float b)
{
    return a <= b;
}

static __inline__ int vgiBits(float f)
{
    VGIFloatBits u;

    u.f = f;
    return u.i;
}

static __inline__ void vgiVecSub(VGIVec *d, const VGIVec *a, const VGIVec *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
}

static __inline__ float vgiVecDot(const VGIVec *a, const VGIVec *b)
{
    return a->x * b->x + a->y * b->y;
}

static __inline__ int vgiPositive(int x)
{
    int s = x > 0;

    return x & -s;
}

static __inline__ int vgiLog2(float v)
{
    return vgiBits(v) - 0x3f800000;
}

static __inline__ int vgiRampLevel(float v)
{
    int x;

    if (v > 0.0f) {
        x = vgiLog2(v);
        x = vgiPositive(x + (17 << 23));
    } else {
        x = 0;
    }
    return x >> 1;
}

static __inline__ float vgiDot(float ax, float ay, float bx, float by)
{
    return ax * bx + ay * by;
}

int vgiLinearSetup(VGIRampState *st, const VGIVec *p0, const VGIVec *p1, const VGIColor14 *ramp, int mode, const float *m)
{
    VGIVec d;
    float ax, ay;
    float bx, by;
    float dx, dy;
    float ox, oy;
    float length;
    float inv;
    float x;
    float y;
    int level;

    vgiVecSub(&d, p1, p0);
    length = vgiVecDot(&d, &d);
    if (hgLessEqual(length, 0.0f)) {
        st->color = *(mode == 0x1c01 ? ramp : ramp + 255);
        return 1;
    }
    inv = 1.0f / length;
    ax = m[0];
    ay = m[3];
    bx = m[1];
    by = m[4];
    dx = d.x;
    dy = d.y;
    x = vgiDot(ax, ay, dx, dy) * inv;
    y = vgiDot(bx, by, dx, dy) * inv;
    level = vgiRampLevel(x * x + y * y);
    if (level >> 23 > 7) {
        if (mode == 0x1c00) {
            level = 8 << 23;
        } else {
            st->color = ramp[510];
            return 1;
        }
    }
    st->level = level >> 9;
    ox = m[2] - p0->x;
    oy = m[5] - p0->y;
    st->dx = x;
    st->dy = y;
    st->offset = vgiDot(ox, oy, d.x, d.y) * inv;
    st->source = st->texels;
    st->filter = (st->level & 0x3fff) ? 2 : 6;
    st->mode = mode;
    st->ramp = ramp;
    st->unk0a4 = 0;
    return 0;
}
