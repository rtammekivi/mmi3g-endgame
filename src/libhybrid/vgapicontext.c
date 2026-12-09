#include <string.h>
#include "vgi.h"

void vgiContextDestroy(VGIContext *ctx)
{
    vgiClearPaints(ctx, 3);
    vgiImageRelease(ctx->image, 2);
    if (--ctx->handles->unk0 == 0)
        vgiQueueDestroy(ctx->handles);
    vgiPathDataDestroy(ctx->unk368);
    vgiFreeTagged2(0xbabe07ca, ctx->unk4ac);
    vgiUnk40ec4(ctx->unk36c);
    vgiPathCacheDestroy(&ctx->pathCache);
    if (ctx->unk4cc != 0)
        vgiFreeTagged(VGI_QUEUE_TAG, ctx->unk4cc);
    vgiFreeTagged(VGI_QUEUE_TAG, ctx);
}

void vgiContextFinish(VGIContext *ctx)
{
    if (ctx->handles->head != ctx->handles->tail) {
        vgiFenceWait(ctx->fence);
        while (vgiQueuePop(ctx->handles, 0) != 0)
            ;
    }
}

void vgiContextReplaceFence(VGIContext *ctx, void *fence)
{
    int i;
    for (i = 0; i < 64; i++) {
        if (ctx->handles->states[i].bind.fence != 0 && ctx->handles->states[i].bind.fence == fence)
            ctx->handles->states[i].bind.fence = ctx->fence;
    }
}

void vgiContextReplaceTarget(VGIContext *ctx, VGIImage *from)
{
    VGIImage *to = ctx->unk354->target;
    int i;
    for (i = 0; i < 64; i++) {
        VGIState *st = &ctx->handles->states[i];
        if (st->unk2c8 != 0 && st->unk2c8 == from) {
            st->unk2c8 = to;
            if (st->unk060 != 0)
                st->unk060 = ctx->unk358;
            st->unk064 = ctx->unk35c;
            st->unk058 = (int)ctx->pathCache.unk18;
        }
    }
}

static void *vgiRealloc(void *p, unsigned size)
{
    if (size > 0x82494)
        return 0;
    return vgiReallocTagged(VGI_QUEUE_TAG, p, size);
}

static __inline__ int vgiMax(int a, int b)
{
    if (a < b)
        a = b;
    return a;
}

static __inline__ int vgiScratchSize(int w)
{
    int k = vgiUnk371e8(w);
    int n = 8192;
    if (n < k)
        n = k;
    return vgiMax(vgiUnk2c964(), n);
}

static __inline__ void vgiContextFreeScratch(VGIContext *ctx)
{
    if (ctx->pathCache.unk18 != 0) {
        vgiFreeTagged(VGI_QUEUE_TAG, ctx->pathCache.unk18);
        ctx->pathCache.unk18 = 0;
    }
}

int vgiContextSetTarget(VGIContext *ctx, VGIObject *t)
{
    int changed = t != ctx->unk354;
    int w = 0;
    int h = 0;
    int size = 0;
    VGIImage *old = 0;
    int newSize;
    if (changed && ctx->unk354 != 0) {
        old = ctx->unk354->target;
        w = old->width;
        h = old->height;
        size = vgiScratchSize(w);
        vgiImageRelease((VGIImageRef *)ctx->unk354, 0);
    }
    ctx->unk354 = 0;
    if (changed && t != 0) {
        VGIImage *nt = t->target;
        newSize = vgiScratchSize(nt->width);
        if (w != nt->width || h != nt->height) {
            void *fence = ctx->fence;
            if (fence != 0) {
                vgiRasterDestroy(fence);
                ctx->fence = 0;
            }
            ctx->fence = vgiRasterCreate(nt->width, nt->height, vgiRealloc);
            if (ctx->fence == 0)
                return 0;
            if (fence != 0)
                vgiContextReplaceFence(ctx, fence);
        }
        if (size != newSize) {
            vgiContextFreeScratch(ctx);
            ctx->pathCache.unk18 = vgiAllocTagged(VGI_QUEUE_TAG, newSize);
            if (ctx->pathCache.unk18 == 0)
                return 0;
        }
        t->refs++;
    } else if (t == 0) {
        if (ctx->fence != 0) {
            vgiRasterDestroy(ctx->fence);
            ctx->fence = 0;
        }
        vgiContextFreeScratch(ctx);
    }
    ctx->unk354 = t;
    if (old != 0)
        if (t != 0)
            vgiContextReplaceTarget(ctx, old);
    return 1;
}

int vgiIsImage(VGIContext *ctx, VGHandle h)
{
    int r = 0;
    if (h != 0 && vgiQueueFind(ctx->handles, h, 0))
        r = 1;
    return r;
}

int vgiIsPath(VGIContext *ctx, VGPath h)
{
    int r = 0;
    if (h != 0 && vgiQueueFind(ctx->handles, h, 1))
        r = 1;
    return r;
}

int vgiIsPaint(VGIContext *ctx, VGPaint h)
{
    int r = 0;
    if (h != 0 && vgiQueueFind(ctx->handles, h, 2))
        r = 1;
    return r;
}

void vgiReleaseImage(VGIContext *ctx, VGHandle h)
{
    vgiQueueRemove(ctx->handles, h, 0);
}

void vgiReleasePath(VGIContext *ctx, VGPath h)
{
    vgiQueueRemove(ctx->handles, h, 1);
}

void vgiReleasePaint(VGIContext *ctx, VGPaint h)
{
    vgiQueueRemove(ctx->handles, h, 2);
}

void vgiClearPaints(VGIContext *ctx, int modes)
{
    if (modes & 2) {
        if (ctx->fillPaint != 0)
            vgiImageRelease((VGIImageRef *)ctx->fillPaint, 2);
        ctx->fillPaint = 0;
    }
    if (modes & 1) {
        if (ctx->strokePaint != 0)
            vgiImageRelease((VGIImageRef *)ctx->strokePaint, 2);
        ctx->strokePaint = 0;
    }
}

void vgiPaintUsed(VGIContext *ctx, VGIPaint *p)
{
    vgiQueueWaitSurface(ctx->handles, (VGISurface *)p);
}

int vgiPaintSnapshot(VGIPaintRef **out, VGPaint h)
{
    VGIPaint *p = vgiPaintObject(h);
    VGIPaintRef *r;
    VGIPaint *c;
    if (p->unk6c == 0 && p->unk4c == 0) {
        r = vgiAllocTagged(VGI_QUEUE_TAG, sizeof *r);
        if (r == 0)
            return 0;
        memset(r, 0, sizeof *r);
        c = vgiAllocTagged(VGI_QUEUE_TAG, sizeof *c);
        if (c == 0) {
            vgiFreeTagged(VGI_QUEUE_TAG, r);
            return 0;
        }
        vgiPaintCopy(c, p);
        if (c->image != 0) {
            c->image->target->refs++;
            c->image->refs++;
        }
    } else
        return 0;
    c->unk08 = r;
    c->unk00 = ((VGIObject *)h)->target->unk00;
    c->unk04 = ((VGIObject *)h)->target->unk04;
    r->paint = c;
    *out = r;
    return 1;
}

void vgiPaintChanged(VGIContext *ctx, VGIPaint *p)
{
    if (p->unk70 != 0) {
        VGIPaintRef *ref = 0;
        VGIObject *h = (VGIObject *)vgiPaintImage(p);
        p->unk70 = 0;
        if (vgiPaintSnapshot(&ref, h))
            vgiQueueReplace(ctx->handles, (VGISurface *)ref->paint, (VGISurface *)h->target);
        else
            vgiQueueWaitObject(ctx->handles, (VGISurface *)p);
    }
}

VGHandle vgiRegisterImage(VGIContext *ctx, void *p)
{
    return (VGHandle)vgiQueueAdd(ctx->handles, p, 0);
}

VGPath vgiRegisterPath(VGIContext *ctx, void *p)
{
    return (VGPath)vgiQueueAdd(ctx->handles, p, 1);
}

VGPaint vgiRegisterPaint(VGIContext *ctx, void *p)
{
    return (VGPaint)vgiQueueAdd(ctx->handles, p, 2);
}

void vgiSetFillPaint(VGIContext *ctx, VGPaint paint)
{
    if (paint != 0)
        ((VGIImageRef *)paint)->refs++;
    ctx->fillPaint = paint;
}

void vgiSetStrokePaint(VGIContext *ctx, VGPaint paint)
{
    if (paint != 0)
        ((VGIImageRef *)paint)->refs++;
    ctx->strokePaint = paint;
}

void vgiContextSetSurfaces(VGIContext *ctx, void *a, void *b)
{
    ctx->unk358 = a;
    ctx->unk35c = b;
}

static __inline__ VGIState *vgiQueueLast(VGIQueue *q)
{
    volatile int *t = &q->tail;
    return *t != 0 ? &q->states[*t - 1] : &q->states[63];
}

VGIState *vgiContextPushPaint(VGIContext *ctx, VGIPaint *p)
{
    VGIImage *t = 0;
    vgiQueueWaitSurface(ctx->handles, (VGISurface *)p);
    if (p->image != 0) {
        t = p->image->target;
        vgiQueueWaitSurface(ctx->handles, (VGISurface *)t);
    }
    vgiQueuePush(ctx->handles, ctx->fence, 0, (VGISurface *)p, (VGISurface *)t);
    p->unk70 = 1;
    return vgiQueueLast(ctx->handles);
}

VGIState *vgiContextPush(VGIContext *ctx)
{
    vgiQueuePush(ctx->handles, ctx->fence, 0, 0, 0);
    return vgiQueueLast(ctx->handles);
}
