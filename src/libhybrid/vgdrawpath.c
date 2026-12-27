#include "vgi.h"

typedef struct VGIPathCall {
    VGIPath *src;
    int kind;
    float *matrix;
    float width;
    int cap;
    int join;
    float miter;
    float *dashes;
    int numDashes;
    float dashPhase;
    int resetPhase;
} VGIPathCall;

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

typedef union VGIBits {
    float f;
    unsigned i;
} VGIBits;

extern unsigned hgFloatCleanFinite(unsigned x) __attribute__((const));
extern int vgiApiTryLock(int a, int b);
extern void vgiApiUnlock(int a, int b);
extern VGIState *vgiContextPushPaint(VGIContext *ctx, VGIPaint *p);
extern void vgiStateSetup(VGIState *st, VGIContext *ctx, VGIImage *target, void *c, void *d, void *e, int f);
extern int vgiStateSetPaint(VGIState *st, VGIPaint *paint, int quality, float r, float g, float b, float a, const float *m);
extern void vgiSetValue(VGIState *st, int v);
extern int vgiStateIsOpaque(VGIState *st);
extern VGIPaint *vgiPaintObject(VGPaint paint);
extern void vgiMatrixMul(float *out, const float *a, const float *b);
extern int vgiMatrixInvert(float *out, const float *a);
extern void vgiFillSpans(void);
extern int vgiPathApply(void *o, VGIPathCall *c, VGIFillJob *job);

static __inline__ float vgiClean(float x)
{
    VGIBits u;

    u.f = x;
    u.i = hgFloatCleanFinite(u.i);
    return u.f;
}

static __inline__ void vgiRowSet(float *d, float x, float y, float z)
{
    d[0] = x;
    d[1] = y;
    d[2] = z;
}

static __inline__ void vgiMatrixClean(float *m)
{
    m[0] = vgiClean(m[0]);
    m[1] = vgiClean(m[1]);
    m[2] = vgiClean(m[2]);
    m[3] = vgiClean(m[3]);
    m[4] = vgiClean(m[4]);
    m[5] = vgiClean(m[5]);
    m[6] = vgiClean(m[6]);
    m[7] = vgiClean(m[7]);
    m[8] = vgiClean(m[8]);
}

static __inline__ void vgiPairSet(float *a, float *b, float x, float y)
{
    *a = x;
    *b = y;
}

static __inline__ void vgiMatrixAffineFill(float *m)
{
    float *row = &m[6];

    row[1] = 0.0f;
    row[2] = 1.0f;
    m[0] = vgiClean(*(volatile float *)&m[0]);
    m[1] = vgiClean(*(volatile float *)&m[1]);
    m[2] = vgiClean(*(volatile float *)&m[2]);
    m[3] = vgiClean(*(volatile float *)&m[3]);
    m[4] = vgiClean(*(volatile float *)&m[4]);
    m[5] = vgiClean(*(volatile float *)&m[5]);
    row[0] = vgiClean(0.0f);
    m[7] = vgiClean(*(volatile float *)&m[7]);
    m[8] = vgiClean(*(volatile float *)&m[8]);
}

static __inline__ void vgiMatrixAffineStroke(float *m)
{
    vgiRowSet(&m[6], 0.0f, 0.0f, 1.0f);
    vgiMatrixClean(m);
}

static __inline__ void vgiMatrixCopyAffine(float *d, const float *s)
{
    float a = s[0];
    float b;

    d[0] = a;
    d[1] = s[1];
    d[2] = s[2];
    b = s[3];
    d[4] = s[4];
    d[5] = s[5];
    vgiPairSet(&d[7], &d[8], 0.0f, 1.0f);
    d[0] = vgiClean(a);
    d[1] = vgiClean(*(volatile float *)&d[1]);
    d[2] = vgiClean(*(volatile float *)&d[2]);
    d[3] = vgiClean(b);
    d[4] = vgiClean(*(volatile float *)&d[4]);
    d[5] = vgiClean(*(volatile float *)&d[5]);
    d[6] = vgiClean(0.0f);
    d[7] = vgiClean(*(volatile float *)&d[7]);
    d[8] = vgiClean(*(volatile float *)&d[8]);
}

void vgDrawPath(VGPath path, int modes)
{
    VGIContext *ctx = vgiGetContext(1);
    VGIPathCall call;
    VGIFillJob job;
    float m[9];
    VGIImage *target;

    if (ctx == 0)
        return;
    vgiLock(1);
    if (!vgiIsPath(ctx, path)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        vgiUnlock(1);
        return;
    }
    if (modes == 0 || (modes & ~3)) {
        vgiSetError(ctx, 0x1001);
        vgiUnlock(1);
        return;
    }
    if (!(modes & 3)) {
        vgiUnlock(1);
        return;
    }
    if (!vgiApiTryLock(1, 1)) {
        vgiSetError(ctx, 0x1002);
        vgiUnlock(1);
        return;
    }
    target = 0;
    if (ctx->unk354 != 0)
        target = ctx->unk354->target;
    if (target == 0) {
        vgiApiUnlock(1, 1);
        vgiUnlock(1);
        return;
    }
    call.src = vgiPathObject(path);
    call.matrix = m;
    vgiMatrixCopyAffine(m, ctx->params.matrices[0]);
    job.raster = ctx->fence;
    job.quality = ctx->params.renderingQuality;
    job.callback = vgiFillSpans;
    job.scissoring = ctx->params.scissoring;
    job.numScissors = ctx->params.numScissors;
    job.scissors = ctx->params.scissors;
    if (modes & 2) {
        float inv[9];

        vgiMatrixMul(inv, m, ctx->params.matrices[2]);
        if (vgiMatrixInvert(inv, inv)) {
            VGIPaint *paint = vgiPaintObject((VGPaint)ctx->image);
            VGPaint fill = ctx->fillPaint;
            VGIState *st;

            vgiMatrixAffineFill(inv);
            if (fill != 0)
                paint = vgiPaintObject(fill);
            st = vgiContextPushPaint(ctx, paint);
            vgiStateSetup(st, ctx, target, ctx->params.masking ? ctx->unk358 : 0, ctx->unk35c,
                ctx->pathCache.unk18, ctx->params.blendMode);
            if (!vgiStateSetPaint(st, paint, ctx->params.imageQuality, ctx->params.tileFill[0],
                    ctx->params.tileFill[1], ctx->params.tileFill[2], ctx->params.tileFill[3], inv)) {
                vgiSetError(ctx, 0x1002);
                vgiApiUnlock(1, 1);
                vgiUnlock(1);
                return;
            }
            vgiSetValue(st, ctx->font);
            call.kind = 2;
            job.fillRule = ctx->params.fillRule;
            job.state = st;
            job.solid = vgiStateIsOpaque(st);
            if (!vgiPathApply(ctx->unk368, &call, &job)) {
                vgiSetError(ctx, 0x1002);
                vgiApiUnlock(1, 1);
                vgiUnlock(1);
                return;
            }
        }
    }
    if ((modes & 1) && ctx->params.strokeWidth > 0.0f) {
        float inv[9];

        vgiMatrixMul(inv, m, ctx->params.matrices[3]);
        if (vgiMatrixInvert(inv, inv)) {
            VGIPaint *paint = vgiPaintObject((VGPaint)ctx->image);
            VGPaint stroke = ctx->strokePaint;
            VGIState *st;

            vgiMatrixAffineStroke(inv);
            if (stroke != 0)
                paint = vgiPaintObject(stroke);
            st = vgiContextPushPaint(ctx, paint);
            vgiStateSetup(st, ctx, target, ctx->params.masking ? ctx->unk358 : 0, ctx->unk35c,
                ctx->pathCache.unk18, ctx->params.blendMode);
            if (!vgiStateSetPaint(st, paint, ctx->params.imageQuality, ctx->params.tileFill[0],
                    ctx->params.tileFill[1], ctx->params.tileFill[2], ctx->params.tileFill[3], inv)) {
                vgiSetError(ctx, 0x1002);
                vgiApiUnlock(1, 1);
                vgiUnlock(1);
                return;
            }
            vgiSetValue(st, ctx->font);
            call.kind = 1;
            call.width = ctx->params.strokeWidth;
            call.cap = ctx->params.capStyle;
            call.join = ctx->params.joinStyle;
            call.miter = ctx->params.miterLimit;
            call.dashes = ctx->params.dashes;
            call.numDashes = ctx->params.numDashes;
            call.dashPhase = ctx->params.dashPhase;
            call.resetPhase = ctx->params.unk274;
            job.fillRule = 0x1901;
            job.state = st;
            job.solid = vgiStateIsOpaque(st);
            if (!vgiPathApply(ctx->unk368, &call, &job)) {
                vgiSetError(ctx, 0x1002);
                vgiApiUnlock(1, 1);
                vgiUnlock(1);
                return;
            }
        }
    }
    vgiApiUnlock(1, 1);
    vgiUnlock(1);
}
