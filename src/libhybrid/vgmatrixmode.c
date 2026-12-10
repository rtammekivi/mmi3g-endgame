#include "vgi.h"

void *vgiCurrentMatrix(VGIContext *ctx)
{
    switch (ctx->unk000[0]) {
    case 0x1400:
        return (char *)ctx + 0x2b4;
    case 0x1401:
        return (char *)ctx + 0x2d8;
    case 0x1402:
        return (char *)ctx + 0x2fc;
    default:
        return (char *)ctx + 0x320;
    }
}
