#include <string.h>
#include "vgi.h"

typedef struct VGIBlock VGIBlock;

extern VGIQueue *vgiQueueCreate(void);
extern void *vgiPathDataCreate(void);
extern int vgiHolderFirst(void *p);
extern VGIBlock *vgiRawBlockCreate(unsigned tag, unsigned size);
extern void *vgiRawLoadWord(VGIBlock *p);
extern int hgHeapInit(void *h, void *(*alloc)(int size), void (*free)(void *p), void (*moved)(void), void *owner,
    int size, int count, int cellSize);
extern void vgiPathCacheClear(VGIPathCache *p);
extern void *vgiAlloc(int size) __attribute__((visibility("hidden")));
extern void vgiFree(void *p) __attribute__((visibility("hidden")));
extern void hgeglNop(void);

#define VGI_HEAP_TAG 0xbabe07ca

static __inline__ void vgiQueueRelease(VGIContext *ctx)
{
    if (--ctx->handles->unk0 == 0)
        vgiQueueDestroy(ctx->handles);
}

static __inline__ void vgiMatrixIdentity(float *m)
{
    float one = 1.0f;
    float zero = 0.0f;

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

VGIContext *vgiContextCreate(VGIContext *share)
{
    VGIContext *ctx = vgiAllocTagged(VGI_QUEUE_TAG, sizeof *ctx);
    void *paint;
    VGIImageRef *h;

    if (ctx == 0)
        return 0;
    memset(ctx, 0, sizeof *ctx);
    if (share != 0)
        ctx->handles = share->handles;
    else
        ctx->handles = vgiQueueCreate();
    if (ctx->handles == 0) {
        vgiFreeTagged(VGI_QUEUE_TAG, ctx);
        return 0;
    }
    ctx->handles->unk0++;
    paint = vgiPaintCreate();
    if (paint == 0) {
        vgiQueueRelease(ctx);
        vgiFreeTagged(VGI_QUEUE_TAG, ctx);
        return 0;
    }
    h = vgiRegisterPaint(ctx, paint);
    if (h == 0) {
        vgiPaintDestroy(paint);
        vgiQueueRelease(ctx);
        vgiFreeTagged(VGI_QUEUE_TAG, ctx);
        return 0;
    }
    h->refs++;
    vgiReleasePaint(ctx, h);
    ctx->image = h;
    memset(ctx->params.scissors, 0, sizeof ctx->params.scissors);
    memset(ctx->params.dashes, 0, sizeof ctx->params.dashes);
    ctx->unk368 = vgiPathDataCreate();
    if (ctx->unk368 == 0) {
        vgiImageRelease((VGITableNode *)ctx->image, 2);
        vgiQueueRelease(ctx);
        vgiFreeTagged(VGI_QUEUE_TAG, ctx);
        return 0;
    }
    vgiMatrixIdentity(ctx->params.matrices[0]);
    vgiMatrixIdentity(ctx->params.matrices[1]);
    vgiMatrixIdentity(ctx->params.matrices[2]);
    vgiMatrixIdentity(ctx->params.matrices[3]);
    ctx->params.matrixMode = 0x1400;
    ctx->params.fillRule = VG_EVEN_ODD;
    ctx->params.imageQuality = 2;
    ctx->params.renderingQuality = VG_RENDERING_QUALITY_BETTER;
    ctx->params.blendMode = 0x2001;
    ctx->params.imageMode = 0x1f00;
    ctx->params.numScissors = 0;
    ctx->params.strokeWidth = 1.0f;
    ctx->params.capStyle = VG_CAP_BUTT;
    ctx->params.joinStyle = VG_JOIN_MITER;
    ctx->params.miterLimit = 4.0f;
    ctx->params.numDashes = 0;
    ctx->params.dashPhase = 0.0f;
    ctx->params.unk274 = 0;
    ctx->params.tileFill[0] = 0.0f;
    ctx->params.tileFill[1] = 0.0f;
    ctx->params.tileFill[2] = 0.0f;
    ctx->params.tileFill[3] = 0.0f;
    ctx->params.clearColor[0] = 0.0f;
    ctx->params.clearColor[1] = 0.0f;
    ctx->params.clearColor[2] = 0.0f;
    ctx->params.clearColor[3] = 0.0f;
    ctx->params.masking = 0;
    ctx->params.scissoring = 0;
    ctx->params.pixelLayout = 0x1300;
    ctx->params.filterPremultiplied = 1;
    ctx->params.filterChannels = 15;
    ctx->fillPaint = 0;
    ctx->strokePaint = 0;
    ctx->unk34c = 0;
    ctx->unk354 = 0;
    ctx->unk358 = 0;
    ctx->unk35c = 0;
    ctx->fence = 0;
    ctx->pathCache.unk18 = 0;
    ctx->unk4cc = 0;
    ctx->unk4d0 = 0;
    ctx->font = vgiHolderFirst(ctx->handles->font);
    ctx->unk4ac = vgiRawBlockCreate(VGI_HEAP_TAG, 0x4000);
    if (ctx->unk4ac == 0) {
        vgiPathDataDestroy(ctx->unk368);
        vgiImageRelease((VGITableNode *)ctx->image, 2);
        vgiQueueRelease(ctx);
        vgiFreeTagged(VGI_QUEUE_TAG, ctx);
        return 0;
    }
    if (!hgHeapInit(ctx->unk36c, vgiAlloc, vgiFree, hgeglNop, vgiRawLoadWord(ctx->unk4ac), 0x4000, 64, 72)) {
        vgiFreeTagged2(VGI_HEAP_TAG, ctx->unk4ac);
        vgiPathDataDestroy(ctx->unk368);
        vgiImageRelease((VGITableNode *)ctx->image, 2);
        vgiQueueRelease(ctx);
        vgiFreeTagged(VGI_QUEUE_TAG, ctx);
        return 0;
    }
    vgiPathCacheClear(&ctx->pathCache);
    return ctx;
}
