typedef union {
    int i;
    float f;
} VGIFloatBits;

typedef struct VGIRampState {
    char unk000[0x98];
    int desc[2];
    int mode;
    int unk0a4[2];
    int sv;
    int count;
    int u;
    int v;
    int unk0bc;
    int level;
    int shift;
} VGIRampState;

extern int hgFixedToBits(int v, int shift) __asm__("FUN_000420cc");
extern int hgFrac(int x) __asm__("FUN_00042f20");
extern int hgBitsToFixed(int x, int shift) __asm__("FUN_000422f8");

static __inline__ int vgiBits(float f)
{
    VGIFloatBits u;
    u.f = f;
    return u.i;
}

static __inline__ float vgiFloat(int i)
{
    VGIFloatBits u;
    u.i = i;
    return u.f;
}

static __inline__ int vgiMin(int a, int b)
{
    if (a > b)
        a = b;
    return a;
}

static __inline__ int vgiNonNegative(int x)
{
    return x & ~(x >> 31);
}

void vgiRampTexelBase(VGIRampState *a, int sv, int n1, int count, float x, float y, float z, int n3)
{
    float p = vgiFloat(hgFixedToBits(2 * n1 + 1, -1));
    float q = vgiFloat(hgFixedToBits(2 * n3 + 1, -1));
    float t0 = x * p + y * q;
    float w = t0 + z;
    int s = a->level >> 14;
    int u, v, e, k;

    if (a->mode == 0x1c01) {
        u = hgBitsToFixed(hgFrac(vgiBits(w)), 22 - s);
        v = hgBitsToFixed(hgFrac(vgiBits(x)), 22 - s);
    } else if (a->mode == 0x1c02) {
        float h = 0.5f;
        float t = vgiFloat(hgFrac(vgiBits(w * h)));
        int sh = 22 - s;
        u = hgBitsToFixed(vgiBits(t + t), sh);
        t = vgiFloat(hgFrac(vgiBits(x * h)));
        v = hgBitsToFixed(vgiBits(t + t), sh);
    } else {
        float w2 = (float)(count - 1) * x + w;
        unsigned m = vgiBits(w) * 2;
        unsigned m2 = vgiBits(w2) * 2;
        if (m2 > m)
            m = m2;
        e = (m >> 24) - 127;
        e = vgiNonNegative(vgiMin(e, 31));
        k = 22 - s - e;
        u = hgBitsToFixed(vgiBits(w), k);
        k = 22 - s - e;
        v = hgBitsToFixed(vgiBits(x), k);
        a->shift = e;
    }
    a->sv = sv;
    a->u = u;
    a->v = v;
    a->count = count;
    ((void (*)(int, int *, int *))(*(void ***)((char *)a + 0x2fc))[9])(*(int *)((char *)a + 0x304), a->desc, &a->sv);
}
