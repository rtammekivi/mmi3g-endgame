#include "vgi.h"
#include "vg.h"

extern float *vgiCurrentMatrix(VGIContext *ctx);
extern void vgiMatrixMul(float *out, const float *a, const float *b) __asm__("FUN_0002d64c");
extern int hgFloatClean(int bits);

typedef union VGIBits {
    float f;
    int i;
} VGIBits;

static __inline__ float vgiClean(float x)
{
    VGIBits u;
    u.f = x;
    u.i = hgFloatClean(u.i);
    return u.f;
}

static __inline__ __attribute__((always_inline)) void vgiMatrixLoad(float *n, const float *m);

static __inline__ void vgiMatrixLoad(float *n, const float *m)
{
    float t1, t2, t3, t4, t5, t6, t7, t8;

    n[0] = vgiClean(m[0]);
    t1 = vgiClean(m[3]);
    t2 = vgiClean(m[6]);
    t3 = vgiClean(m[1]);
    t4 = vgiClean(m[4]);
    t5 = vgiClean(m[7]);
    t6 = vgiClean(m[2]);
    t7 = vgiClean(m[5]);
    t8 = vgiClean(m[8]);
    n[1] = t1;
    n[2] = t2;
    n[3] = t3;
    n[4] = t4;
    n[5] = t5;
    n[6] = t6;
    n[7] = t7;
    n[8] = t8;
}

static __inline__ void vgiAffineRow(float *d, float x, float y, float z)
{
    d[0] = x;
    d[1] = y;
    d[2] = z;
}

void vgMultMatrix(const float *m)
{
    register VGIContext *ctx __asm__("r11") = vgiGetContext(1);
    float n[9];
    float *d;

    if (ctx == 0)
        return;
    if (m == 0 || !vgiIsAligned(m, 4)) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    vgiMatrixLoad(n, m);
    if (ctx->unk000[0] != 0x1401)
        vgiAffineRow(&n[6], 0.0f, 0.0f, 1.0f);
    d = vgiCurrentMatrix(ctx);
    vgiMatrixMul(d, d, n);
    if (ctx->unk000[0] != 0x1401)
        vgiAffineRow(&d[6], 0.0f, 0.0f, 1.0f);
}
