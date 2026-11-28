#include "a2dg.h"

extern void *hgTargetManagerCreate(void *ctx) __asm__("FUN_000126d0");
extern void hgTargetManagerDestroy(void *tm) __asm__("FUN_00012870");
extern void hgTargetManagerRelease(void *tm) __asm__("FUN_00013220");
extern int hgTargetManagerBind(void *tm, void *target) __asm__("FUN_00013298");
extern int hgTargetManagerHeight(void *tm) __asm__("FUN_00013444");
extern int hgTargetManagerWidth(void *tm) __asm__("FUN_00013454");

typedef struct A2DGGraphics2D {
    void *ctx;
    int unk04;
    int unk08;
    VGPaint paint;
    A2DGPaint *fillPaint;
    A2DGPaint *strokePaint;
    A2DGTransform *transform;
    VGPath rectPath;
    unsigned char *rectSegments;
    float *rect;
    int width;
    int height;
    void *targets;
    int maxDashes;
    int maxStops;
} A2DGGraphics2D;

void A2DGGraphics2D_destroy(A2DGGraphics2D *g);
void A2DGGraphics2D_setFillRule(A2DGGraphics2D *g, int rule);
void A2DGGraphics2D_setStrokeWidth(A2DGGraphics2D *g, float w);
void A2DGGraphics2D_setStrokeMiterLimit(A2DGGraphics2D *g, float l);
void A2DGGraphics2D_setStrokeCapStyle(A2DGGraphics2D *g, int s);
void A2DGGraphics2D_setStrokeLineJoinStyle(A2DGGraphics2D *g, int s);
void A2DGGraphics2D_setStrokeDashArray(A2DGGraphics2D *g, HGJArray *a);
void A2DGGraphics2D_setStrokeDashPhase(A2DGGraphics2D *g, float phase);
void A2DGGraphics2D_setRenderingQuality(A2DGGraphics2D *g, int q);
void A2DGGraphics2D_clearRect(A2DGGraphics2D *g, int x, int y, int w, int h, int color);
void A2DGGraphics2D_resetClip(A2DGGraphics2D *g);

static float g2dFlip[9] = { 1.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f };

static void g2dPrepare(A2DGGraphics2D *g, int modes)
{
    A2DGTransform *t;
    A2DGTransform *pt;

    if (g->transform != 0) {
        t = g->transform;
        if (t->dirty) {
            vgSeti(VG_MATRIX_MODE, VG_MATRIX_PATH_USER_TO_SURFACE);
            g2dFlip[7] = g->height;
            vgLoadMatrix(g2dFlip);
            if (t->identity == 0)
                vgMultMatrix(t->m);
            t->dirty = 0;
        }
    } else {
        vgSeti(VG_MATRIX_MODE, VG_MATRIX_PATH_USER_TO_SURFACE);
        g2dFlip[7] = g->height;
        vgLoadMatrix(g2dFlip);
    }
    if ((modes & VG_STROKE_PATH) && g->strokePaint != 0) {
        pt = g->strokePaint->transform;
        if (pt != 0) {
            if (pt->strokeDirty) {
                vgSeti(VG_MATRIX_MODE, VG_MATRIX_STROKE_PAINT_TO_USER);
                vgLoadMatrix(pt->m);
                pt->strokeDirty = 0;
            }
        } else if (g->strokePaint->type != 1) {
            vgSeti(VG_MATRIX_MODE, VG_MATRIX_STROKE_PAINT_TO_USER);
            vgLoadIdentity();
        }
    }
    if ((modes & VG_FILL_PATH) && g->fillPaint != 0) {
        pt = g->fillPaint->transform;
        if (pt != 0) {
            if (pt->fillDirty) {
                vgSeti(VG_MATRIX_MODE, VG_MATRIX_FILL_PAINT_TO_USER);
                vgLoadMatrix(pt->m);
                pt->fillDirty = 0;
            }
        } else if (g->fillPaint->type != 1) {
            vgSeti(VG_MATRIX_MODE, VG_MATRIX_FILL_PAINT_TO_USER);
            vgLoadIdentity();
        }
    }
}

A2DGGraphics2D *A2DGGraphics2D_create(void *ctx)
{
    A2DGGraphics2D *g = hgAlloc(ctx, sizeof(A2DGGraphics2D), 0, 0, 0);
    unsigned char *s;
    float *r;

    if (g == 0) {
        hgError(ctx, 3, 0);
        return 0;
    }
    hgObjectInit(g, 4, 0, (void (*)(void *))A2DGGraphics2D_destroy, ctx);
    g->unk08 = 0;
    g->targets = hgTargetManagerCreate(ctx);
    if (g->targets == 0) {
        hgError(ctx, 6, "Target manager initialization failed");
        return 0;
    }
    g->paint = vgCreatePaint();
    vgSetParameteri(g->paint, VG_PAINT_TYPE, VG_PAINT_TYPE_COLOR);
    vgSetColor(g->paint, 0xff);
    g->rectPath = vgCreatePath(0, 3, 1.0f, 0.0f, 5, 5, 6);
    if (g->rectPath == 0) {
        hgError(ctx, 3, 0);
        return 0;
    }
    g->rect = hgAlloc(ctx, 25, 0, 0, 0);
    if (g->rect == 0) {
        hgError(ctx, 3, 0);
        return 0;
    }
    g->rectSegments = (unsigned char *)(g->rect + 5);
    g->rectSegments[0] = 2;
    g->rectSegments[1] = 7;
    g->rectSegments[2] = 9;
    g->rectSegments[3] = 7;
    g->rectSegments[4] = 0;
    {
        int *z = (int *)g->rect;
        z[0] = 0;
        z[1] = 0;
        z[2] = 0;
        z[3] = 0;
        z[4] = 0;
    }
    vgAppendPathData(g->rectPath, 5, g->rectSegments, g->rect);
    g->fillPaint = 0;
    g->strokePaint = 0;
    g->transform = 0;
    vgSetPaint(g->paint, VG_FILL_PATH);
    vgSetPaint(g->paint, VG_STROKE_PATH);
    g->height = 0;
    g->width = 0;
    g->maxDashes = vgGeti(VG_MAX_DASH_COUNT);
    g->maxStops = vgGeti(VG_MAX_COLOR_RAMP_STOPS);
    A2DGGraphics2D_setRenderingQuality(g, VG_RENDERING_QUALITY_BETTER);
    A2DGGraphics2D_setStrokeWidth(g, 1.0f);
    A2DGGraphics2D_setStrokeLineJoinStyle(g, VG_JOIN_MITER);
    A2DGGraphics2D_setStrokeCapStyle(g, VG_CAP_BUTT);
    A2DGGraphics2D_setStrokeMiterLimit(g, 4.0f);
    A2DGGraphics2D_setStrokeDashArray(g, 0);
    A2DGGraphics2D_setStrokeDashPhase(g, 0.0f);
    A2DGGraphics2D_setFillRule(g, VG_EVEN_ODD);
    return g;
}

void A2DGGraphics2D_destroy(A2DGGraphics2D *g)
{
    void *ctx = g->ctx;

    if (g->rectPath != 0) {
        vgDestroyPath(g->rectPath);
        g->rectPath = 0;
    }
    if (g->rect != 0) {
        hgFree(ctx, g->rect);
        g->rectSegments = 0;
        g->rect = 0;
    }
    if (g->paint != 0) {
        vgDestroyPaint(g->paint);
        g->paint = 0;
    }
    if (g->targets != 0) {
        hgTargetManagerDestroy(g->targets);
        g->targets = 0;
    }
    hgFree(ctx, g);
}

void A2DGGraphics2D_getIntProperties(A2DGGraphics2D *g, HGJArray *a)
{
    void *ctx = g->ctx;
    int *v = hgjArrayIntsRW2(a, 0, 2);

    if (v == 0) {
        hgError(ctx, 3, 0);
        return;
    }
    v[0] = g->maxDashes;
    v[1] = g->maxStops;
    hgjArrayRelease(a);
}

void A2DGGraphics2D_drawPath(A2DGGraphics2D *g, A2DGPath *p, int modes)
{
    g2dPrepare(g, modes);
    vgDrawPath(p->path, modes);
}

void A2DGGraphics2D_drawRect(A2DGGraphics2D *g, int x, int y, int w, int h, int modes)
{
    g->rect[0] = x;
    g->rect[1] = y;
    g->rect[2] = w;
    g->rect[3] = h;
    g->rect[4] = -g->rect[2];
    vgModifyPathCoords(g->rectPath, 0, 4, g->rect);
    g2dPrepare(g, modes);
    vgDrawPath(g->rectPath, modes);
}

void A2DGGraphics2D_clear(A2DGGraphics2D *g, int color)
{
    A2DGGraphics2D_clearRect(g, 0, 0, g->width, g->height, color);
}

void A2DGGraphics2D_clearRect(A2DGGraphics2D *g, int x, int y, int w, int h, int color)
{
    static float rgba[4];
    void *ctx = g->ctx;
    int err;

    y = g->height - (y + h);
    rgba[0] = hgByteToUnit((color >> 16) & 0xff);
    rgba[1] = hgByteToUnit((color >> 8) & 0xff);
    rgba[2] = hgByteToUnit(color & 0xff);
    rgba[3] = hgByteToUnit((color >> 24) & 0xff);
    vgSetfv(VG_CLEAR_COLOR, 4, rgba);
    vgClear(x, y, w, h);
    err = vgGetError();
    if (err == VG_ILLEGAL_ARGUMENT_ERROR)
        hgError(ctx, 2, "Invalid rectangle dimensions");
    else if (err == VG_OUT_OF_MEMORY_ERROR)
        hgError(ctx, 3, 0);
}

void A2DGGraphics2D_resetClip(A2DGGraphics2D *g)
{
    vgSeti(VG_SCISSORING, 0);
}

void A2DGGraphics2D_setClip(A2DGGraphics2D *g, int x, int y, int w, int h)
{
    int r[4];
    int top = g->height - (y + h);

    r[0] = x;
    r[1] = top;
    r[2] = w;
    r[3] = h;
    vgSeti(VG_SCISSORING, 1);
    vgSetiv(VG_SCISSOR_RECTS, 4, r);
}

void A2DGGraphics2D_getClip(A2DGGraphics2D *g, HGJArray *a)
{
    void *ctx = g->ctx;
    int *r;

    if (a == 0) {
        hgError(ctx, 1, "Null array");
        return;
    }
    if (hgjArrayLength(a) <= 3) {
        hgError(ctx, 5, "Invalid cliprect array");
        return;
    }
    r = hgjArrayIntsRW2(a, 0, 4);
    if (r == 0) {
        hgError(ctx, 3, 0);
        return;
    }
    if (vgGeti(VG_SCISSORING) == 0) {
        r[0] = 0;
        r[1] = 0;
        r[2] = g->width;
        r[3] = g->height;
    } else {
        vgGetiv(VG_SCISSOR_RECTS, 4, r);
        r[1] = g->height - (r[1] + r[3]);
    }
    hgjArrayRelease(a);
}

void A2DGGraphics2D_setPaint(A2DGGraphics2D *g, A2DGPaint *p, int mode)
{
    void *ctx = g->ctx;

    if ((unsigned)(mode - 1) > 1)
        hgError(ctx, 2, "Invalid paint mode");
    vgSetPaint(p != 0 ? p->paint : g->paint, mode);
    if (mode == VG_FILL_PATH) {
        if (g->fillPaint != 0) {
            hgUnref(g, g->fillPaint);
            g->fillPaint = 0;
        }
        if (p != 0) {
            hgRef(g, p);
            g->fillPaint = p;
            if (p->transform != 0)
                p->transform->fillDirty = 1;
        }
    } else {
        if (g->strokePaint != 0) {
            hgUnref(g, g->strokePaint);
            g->strokePaint = 0;
        }
        if (p != 0) {
            hgRef(g, p);
            g->strokePaint = p;
            if (p->transform != 0)
                p->transform->strokeDirty = 1;
        }
    }
}

A2DGPaint *A2DGGraphics2D_getPaint(A2DGGraphics2D *g, int mode)
{
    if (mode == VG_FILL_PATH)
        return g->fillPaint;
    if (mode == VG_STROKE_PATH)
        return g->strokePaint;
    hgError(g->ctx, 2, "Invalid paint mode");
    return 0;
}

void A2DGGraphics2D_setFillRule(A2DGGraphics2D *g, int rule)
{
    void *ctx = g->ctx;

    if ((unsigned)(rule - VG_EVEN_ODD) > 1) {
        hgError(ctx, 2, "Invalid fill rule");
        return;
    }
    vgSeti(VG_FILL_RULE, rule);
}

int A2DGGraphics2D_getFillRule(A2DGGraphics2D *g)
{
    return vgGeti(VG_FILL_RULE);
}

void A2DGGraphics2D_setStrokeWidth(A2DGGraphics2D *g, float w)
{
    void *ctx = g->ctx;

    if (w < 0.0f) {
        hgError(ctx, 2, "Negative stroke width");
        return;
    }
    vgSetf(VG_STROKE_LINE_WIDTH, w);
}

float A2DGGraphics2D_getStrokeWidth(A2DGGraphics2D *g)
{
    return vgGetf(VG_STROKE_LINE_WIDTH);
}

void A2DGGraphics2D_setStrokeMiterLimit(A2DGGraphics2D *g, float l)
{
    void *ctx = g->ctx;

    if (l < 0.0f) {
        hgError(ctx, 2, "Negative miter limit");
        return;
    }
    vgSetf(VG_STROKE_MITER_LIMIT, l);
}

float A2DGGraphics2D_getStrokeMiterLimit(A2DGGraphics2D *g)
{
    return vgGetf(VG_STROKE_MITER_LIMIT);
}

void A2DGGraphics2D_setStrokeCapStyle(A2DGGraphics2D *g, int s)
{
    void *ctx = g->ctx;

    if ((unsigned)(s - VG_CAP_BUTT) > 2) {
        hgError(ctx, 2, "Invalid stroke cap style");
        return;
    }
    vgSeti(VG_STROKE_CAP_STYLE, s);
}

int A2DGGraphics2D_getStrokeCapStyle(A2DGGraphics2D *g)
{
    return vgGeti(VG_STROKE_CAP_STYLE);
}

void A2DGGraphics2D_setStrokeLineJoinStyle(A2DGGraphics2D *g, int s)
{
    void *ctx = g->ctx;

    if ((unsigned)(s - VG_JOIN_MITER) > 2) {
        hgError(ctx, 2, "Invalid line join style");
        return;
    }
    vgSeti(VG_STROKE_JOIN_STYLE, s);
}

int A2DGGraphics2D_getStrokeLineJoinStyle(A2DGGraphics2D *g)
{
    return vgGeti(VG_STROKE_JOIN_STYLE);
}

void A2DGGraphics2D_setStrokeDashArray(A2DGGraphics2D *g, HGJArray *a)
{
    void *ctx = g->ctx;
    int n = 0;
    float *v;

    if (a != 0)
        n = hgjArrayLength(a);
    if (n <= 0) {
        vgSetfv(VG_STROKE_DASH_PATTERN, 0, 0);
        return;
    }
    if (n > g->maxDashes) {
        hgError(ctx, 2, "Too many dashes");
        return;
    }
    v = hgjArrayFloats(a, 0, n);
    if (v == 0) {
        hgError(ctx, 3, 0);
        return;
    }
    vgSetfv(VG_STROKE_DASH_PATTERN, n, v);
    hgjArrayRelease(a);
}

void A2DGGraphics2D_getStrokeDashArray(A2DGGraphics2D *g, HGJArray *a)
{
    void *ctx = g->ctx;
    int n = vgGetVectorSize(VG_STROKE_DASH_PATTERN);
    float *v;

    if (a == 0) {
        hgError(ctx, 1, "Null array");
        return;
    }
    if (hgjArrayLength(a) < n) {
        hgError(ctx, 5, "Array too small");
        return;
    }
    v = hgjArrayFloatsRW2(a, 0, n);
    if (v == 0) {
        hgError(ctx, 3, 0);
        return;
    }
    vgGetfv(VG_STROKE_DASH_PATTERN, n, v);
    hgjArrayRelease(a);
}

int A2DGGraphics2D_getStrokeDashArrayLength(A2DGGraphics2D *g)
{
    return vgGetVectorSize(VG_STROKE_DASH_PATTERN);
}

void A2DGGraphics2D_setStrokeDashPhase(A2DGGraphics2D *g, float phase)
{
    vgSetf(VG_STROKE_DASH_PHASE, phase);
}

float A2DGGraphics2D_getStrokeDashPhase(A2DGGraphics2D *g)
{
    return vgGetf(VG_STROKE_DASH_PHASE);
}

void A2DGGraphics2D_setRenderingQuality(A2DGGraphics2D *g, int q)
{
    void *ctx = g->ctx;

    if ((unsigned)(q - 0x1200) > 2) {
        hgError(ctx, 2, "Invalid rendering quality");
        return;
    }
    vgSeti(VG_RENDERING_QUALITY, q);
}

int A2DGGraphics2D_getRenderingQuality(A2DGGraphics2D *g)
{
    return vgGeti(VG_RENDERING_QUALITY);
}

void A2DGGraphics2D_setTransform(A2DGGraphics2D *g, A2DGTransform *t)
{
    if (g->transform != 0) {
        hgUnref(g, g->transform);
        g->transform = 0;
    }
    if (t != 0) {
        hgRef(g, t);
        g->transform = t;
        t->dirty = 1;
    }
}

A2DGTransform *A2DGGraphics2D_getTransform(A2DGGraphics2D *g)
{
    return g->transform;
}

void A2DGGraphics2D_bindTarget(A2DGGraphics2D *g, void *target)
{
    void *ctx = g->ctx;

    if (hgTargetManagerBind(g->targets, target)) {
        hgError(ctx, 4, "Binding target failed");
        return;
    }
    g->width = hgTargetManagerWidth(g->targets);
    g->height = hgTargetManagerHeight(g->targets);
    if (g->transform != 0)
        g->transform->dirty = 1;
    A2DGGraphics2D_resetClip(g);
}

void A2DGGraphics2D_releaseTarget(A2DGGraphics2D *g)
{
    hgTargetManagerRelease(g->targets);
}
