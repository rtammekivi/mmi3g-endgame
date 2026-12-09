#include "vgi.h"

int vgGetError(void)
{
    VGIContext *ctx = vgiGetContext(1);
    int r;

    if (ctx == 0) {
        r = 0;
    } else {
        int e = ctx->unk34c;

        ctx->unk34c = 0;
        r = e;
    }
    return r;
}
