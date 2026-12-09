#include "vgi.h"
#include "vg.h"

extern float *vgiCurrentMatrix(VGIContext *ctx);
extern int hgFloatClean(int bits);

typedef union VGIBits {
    float f;
    int i;
} VGIBits;

static __inline__ float vgiClean(float x)
{
    VGIBits u;
    float f;

    u.f = x;
    u.i = hgFloatClean(u.i);
    f = u.f;
    return f;
}

void vgLoadMatrix(const float *m)
{
    VGIContext *ctx = vgiGetContext(1);
    float *d;
    float t0, t1, t2, t3, t4, t5, t6, t7, t8;

    if (ctx == 0)
        return;
    if (m == 0 || !vgiIsAligned(m, 4)) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    d = vgiCurrentMatrix(ctx);
    t0 = vgiClean(m[0]);
    t1 = vgiClean(m[3]);
    t2 = vgiClean(m[6]);
    t3 = vgiClean(m[1]);
    t4 = vgiClean(m[4]);
    t5 = vgiClean(m[7]);
    t6 = vgiClean(m[2]);
    t7 = vgiClean(m[5]);
    t8 = vgiClean(m[8]);
    d[0] = t0;
    d[1] = t1;
    d[2] = t2;
    d[3] = t3;
    d[4] = t4;
    d[5] = t5;
    d[6] = t6;
    d[7] = t7;
    d[8] = t8;
    if (ctx->unk000[0] != 0x1401) {
        float zero;
        float one;

        zero = 0.0f;
        one = 1.0f;
        d[6] = zero;
        d[7] = zero;
        d[8] = one;
    }
}
