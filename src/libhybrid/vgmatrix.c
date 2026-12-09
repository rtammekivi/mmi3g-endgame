#include "vgi.h"
#include "vg.h"

extern float *vgiCurrentMatrix(VGIContext *ctx);

void vgLoadIdentity(void)
{
    VGIContext *ctx = vgiGetContext(1);
    float *m;

    if (ctx != 0) {
        float one;
        float zero;

        m = vgiCurrentMatrix(ctx);
        one = 1.0f;
        zero = 0.0f;
        m[0] = one;
        m[1] = zero;
        m[2] = zero;
        m[3] = zero;
        m[4] = one;
        m[5] = zero;
        m[6] = zero;
        m[7] = zero;
        m[8] = one;
    }
}
