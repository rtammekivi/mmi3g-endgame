#include "vgi.h"

typedef struct VGIFillJob {
    void *raster;
    int quality;
    int fillRule;
    void *callback;
    VGIState *state;
    int solid;
    int scissoring;
    int numScissors;
    int *scissors;
} VGIFillJob;

typedef struct VGIVec {
    float x, y;
} VGIVec;

extern VGIState *vgiContextPush(VGIContext *ctx);
extern void vgiStateSetup(VGIState *st, VGIContext *ctx, VGIImage *target, int c, int d, void *e, int f);
extern void vgiStateSetColor(VGIState *st, float r, float g, float b, float a);
extern void vgiSetValue(VGIState *st, int v);
extern void vgiFillSpans(void) __asm__("FUN_0003698c");
extern int vgiPathApplyIdentity(void *o, VGIFillJob *job, VGIVec *points);

void vgClear(int x, int y, int width, int height)
{
    VGIImage *target = 0;
    VGIState *st = 0;
    VGIContext *ctx = vgiGetContext(1);
    VGIVec p[4];
    VGIFillJob job;
    void *scratch;

    if (ctx == 0)
        return;
    if ((width <= 0) | (height <= 0)) {
        vgiSetError(ctx, 0x1001);
        return;
    }
    vgiLock(1);
    if (!vgiApiTryLock(1, 1)) {
        vgiSetError(ctx, 0x1002);
        vgiUnlock(1);
        return;
    }
    if (ctx->unk354 != 0)
        target = ctx->unk354->target;
    if (target == 0) {
        vgiApiUnlock(1, 1);
        vgiUnlock(1);
        return;
    }
    st = vgiContextPush(ctx);
    scratch = ctx->pathCache.unk18;
    vgiStateSetup(st, ctx, target, 0, 0, scratch, 0x2000);
    vgiStateSetColor(st, ctx->params.clearColor[0], ctx->params.clearColor[1],
        ctx->params.clearColor[2], ctx->params.clearColor[3]);
    vgiSetValue(st, ctx->font);
    p[0].x = x;
    p[0].y = y;
    p[1].x = vgiAddSaturate(x, width);
    p[1].y = p[0].y;
    p[2].x = p[1].x;
    p[2].y = vgiAddSaturate(y, height);
    p[3].x = p[0].x;
    p[3].y = p[2].y;
    job.raster = ctx->fence;
    job.quality = 0x1200;
    job.fillRule = 0x1900;
    job.callback = vgiFillSpans;
    job.state = st;
    job.solid = 1;
    job.scissoring = ctx->params.scissoring;
    job.numScissors = ctx->params.numScissors;
    job.scissors = ctx->params.scissors;
    if (!vgiPathApplyIdentity(ctx->unk368, &job, p)) {
        vgiApiUnlock(1, 1);
        vgiUnlock(1);
        vgiSetError(ctx, 0x1002);
        return;
    }
    vgiApiUnlock(1, 1);
    vgiUnlock(1);
}
