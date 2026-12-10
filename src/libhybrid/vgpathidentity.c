typedef struct VGIPathSrc {
    int unk00[9];
    int field24;
} VGIPathSrc;

typedef struct VGIPathOwner {
    int unk00[2];
    VGIPathSrc *src;
} VGIPathOwner;

typedef struct VGIPathCall {
    VGIPathSrc *src;
    int kind;
    float *matrix;
    int unk0c[8];
    float m[9];
} VGIPathCall;

extern int vgiPathGet(VGIPathSrc *s, int a, int b, int c) __asm__("FUN_000344a0");
extern int vgiPathApply(VGIPathOwner *o, VGIPathCall *c, int h) __asm__("FUN_000384b4");

int vgiPathApplyIdentity(VGIPathOwner *o, int h, int x)
{
    VGIPathCall c;
    float one, zero;

    if (!vgiPathGet(o->src, 0, o->src->field24, x))
        return 0;
    c.src = o->src;
    c.kind = 2;
    c.matrix = c.m;
    one = 1.0f;
    zero = 0.0f;
    c.m[0] = one;
    c.m[1] = zero;
    c.m[2] = zero;
    c.m[3] = zero;
    c.m[4] = one;
    c.m[5] = zero;
    c.m[6] = zero;
    c.m[7] = zero;
    c.m[8] = one;
    return vgiPathApply(o, &c, h);
}
