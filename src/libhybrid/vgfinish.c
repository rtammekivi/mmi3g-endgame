#include "vgi.h"

void vgiBackendApiFinish(void)
{
    VGIContext *ctx = vgiGetContext(1);
    if (ctx == 0 || ctx->unk354 == 0)
        return;
    vgiLock(1);
    if (!vgiApiTryLock(1, 1)) {
        vgiSetError(ctx, VG_OUT_OF_MEMORY_ERROR);
        vgiUnlock(1);
        return;
    }
    vgiContextFinish(ctx);
    vgiApiUnlock(1, 1);
    vgiUnlock(1);
}

void vgiBackendApiFlush(void)
{
    VGIContext *ctx = vgiGetContext(1);
    if (ctx == 0 || ctx->unk354 == 0)
        return;
    vgiLock(1);
    if (!vgiApiTryLock(1, 1)) {
        vgiSetError(ctx, VG_OUT_OF_MEMORY_ERROR);
        vgiUnlock(1);
        return;
    }
    vgiContextFinish(ctx);
    vgiPendingFlush(ctx->unk368);
    vgiApiUnlock(1, 1);
    vgiUnlock(1);
}
