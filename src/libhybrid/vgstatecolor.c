typedef struct VGIColor14 {
    unsigned short r, g, b, a;
} VGIColor14;

typedef struct VGIColorState {
    int unk000[4];
    int dirty;
    int unk014[168];
    VGIColor14 color;
} VGIColorState;

typedef union VGIBits {
    float f;
    unsigned i;
} VGIBits;

extern int vgiFtoi(unsigned x);

static __inline__ int vgiRound(float v)
{
    VGIBits u;

    u.f = v;
    return vgiFtoi(u.i);
}

static __inline__ unsigned short vgiUnit14(float v)
{
    v *= 16384.0f;
    if (v < 0.0f)
        return 0;
    if (v > 16384.0f)
        return 16384;
    return vgiRound(v + 0.5f);
}

static __inline__ void vgiColorSet(VGIColor14 *c, float r, float g, float b, float a)
{
    c->r = vgiUnit14(r);
    c->g = vgiUnit14(g);
    c->b = vgiUnit14(b);
    c->a = vgiUnit14(a);
}

void vgiStateSetColor(VGIColorState *s, float r, float g, float b, float a)
{
    s->dirty = 1;
    vgiColorSet(&s->color, r, g, b, a);
}
