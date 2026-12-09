typedef struct VGIBounds {
    char unk00[60];
    float a0, a1, a2, a3;
    int unk4c;
    float b0, b1, b2, b3;
} VGIBounds;

static __inline__ void vgiMinTo(float *d, const float *s, int i)
{
    float o = *d;
    float v = s[i];
    if (!(v > o))
        o = v;
    *d = o;
}

static __inline__ void vgiMaxTo(float *d, const float *s, int i)
{
    float o = *d;
    float v = s[i];
    if (!(o > v))
        o = v;
    *d = o;
}

static __inline__ void vgiMinValue(float *d, float v)
{
    float o = *d;
    if (!(v > o))
        o = v;
    *d = o;
}

static __inline__ void vgiMaxValue(float *d, float v)
{
    float o = *d;
    if (!(o > v))
        o = v;
    *d = o;
}

void vgiBoundsAddX(VGIBounds *b, float x)
{
    vgiMinValue(&b->a0, x);
    vgiMaxValue(&b->a2, x);
}

void vgiBoundsAddY(VGIBounds *b, float y)
{
    vgiMinValue(&b->a1, y);
    vgiMaxValue(&b->a3, y);
}

void vgiBoundsExtend(VGIBounds *b, int second, const float *p)
{
    if (second) {
        vgiMinTo(&b->b0, p, 0);
        vgiMinTo(&b->b1, p, 1);
        vgiMaxTo(&b->b2, p, 0);
        vgiMaxTo(&b->b3, p, 1);
    } else {
        vgiMinTo(&b->a0, p, 0);
        vgiMinTo(&b->a1, p, 1);
        vgiMaxTo(&b->a2, p, 0);
        vgiMaxTo(&b->a3, p, 1);
    }
}
