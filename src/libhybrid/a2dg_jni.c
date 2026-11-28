#include "hgj.h"

extern void A2DGGradientPaint_setStopList(void *, HGJArray *, HGJArray *) __asm__("FUN_0000f8bc");
extern int A2DGGradientPaint_getNumStops(void *) __asm__("FUN_0000faf8");
extern void A2DGGradientPaint_adjustStop(void *, int, float, int) __asm__("FUN_0000fb44");
extern float A2DGGradientPaint_getStopOffset(void *, int) __asm__("FUN_0000fc84");
extern int A2DGGradientPaint_getStopColor(void *, int) __asm__("FUN_0000fcec");
extern void A2DGGradientPaint_setSpreadMethod(void *, int) __asm__("FUN_0000fea4");
extern int A2DGGradientPaint_getSpreadMethod(void *) __asm__("FUN_0000ff00");
extern void A2DGGradientPaint_setGradientTransform(void *, void *) __asm__("FUN_0000ff30");
extern int A2DGGradientPaint_getGradientTransform(void *) __asm__("FUN_0000ffa0");
extern int A2DGGraphics2D_create(int) __asm__("FUN_0001014c");
extern void A2DGGraphics2D_getIntProperties(void *, HGJArray *) __asm__("FUN_00010440");
extern void A2DGGraphics2D_bindTarget(void *, void *) __asm__("FUN_00010f6c");
extern void A2DGGraphics2D_releaseTarget(void *) __asm__("FUN_00010ff4");
extern void A2DGGraphics2D_setPaint(void *, void *, int) __asm__("FUN_0001086c");
extern void A2DGGraphics2D_setFillRule(void *, int) __asm__("FUN_00010998");
extern int A2DGGraphics2D_getFillRule(void *) __asm__("FUN_000109f0");
extern void A2DGGraphics2D_setStrokeWidth(void *, float) __asm__("FUN_00010a1c");
extern float A2DGGraphics2D_getStrokeWidth(void *) __asm__("FUN_00010a90");
extern void A2DGGraphics2D_setStrokeCapStyle(void *, int) __asm__("FUN_00010b5c");
extern int A2DGGraphics2D_getStrokeCapStyle(void *) __asm__("FUN_00010bb4");
extern void A2DGGraphics2D_setStrokeLineJoinStyle(void *, int) __asm__("FUN_00010be0");
extern int A2DGGraphics2D_getStrokeLineJoinStyle(void *) __asm__("FUN_00010c38");
extern void A2DGGraphics2D_setStrokeMiterLimit(void *, float) __asm__("FUN_00010abc");
extern float A2DGGraphics2D_getStrokeMiterLimit(void *) __asm__("FUN_00010b30");
extern int A2DGGraphics2D_getPaint(void *, int) __asm__("FUN_00010948");
extern void A2DGGraphics2D_setStrokeDashArray(void *, HGJArray *) __asm__("FUN_00010c64");
extern void A2DGGraphics2D_getStrokeDashArray(void *, HGJArray *) __asm__("FUN_00010d2c");
extern int A2DGGraphics2D_getStrokeDashArrayLength(void *) __asm__("FUN_00010dfc");
extern void A2DGGraphics2D_setStrokeDashPhase(void *, float) __asm__("FUN_00010e28");
extern float A2DGGraphics2D_getStrokeDashPhase(void *) __asm__("FUN_00010e54");
extern void A2DGGraphics2D_setRenderingQuality(void *, int) __asm__("FUN_00010e80");
extern int A2DGGraphics2D_getRenderingQuality(void *) __asm__("FUN_00010ed8");
extern void A2DGGraphics2D_drawPath(void *, void *, int) __asm__("FUN_000104ac");
extern void A2DGGraphics2D_drawRect(void *, int, int, int, int, int) __asm__("FUN_000104f0");
extern void A2DGGraphics2D_clear(void *, int) __asm__("FUN_00010594");
extern void A2DGGraphics2D_clearRect(void *, int, int, int, int, int) __asm__("FUN_000105cc");
extern void A2DGGraphics2D_setClip(void *, int, int, int, int) __asm__("FUN_00010720");
extern void A2DGGraphics2D_getClip(void *, HGJArray *) __asm__("FUN_00010774");
extern void A2DGGraphics2D_resetClip(void *) __asm__("FUN_000106f0");
extern void A2DGGraphics2D_setTransform(void *, void *) __asm__("FUN_00010f04");
extern int A2DGGraphics2D_getTransform(void *) __asm__("FUN_00010f5c");
extern void A2DGLinearGradientPaint_setGradientVector(void *, float, float, float, float) __asm__("FUN_00011020");
extern void A2DGLinearGradientPaint_getGradientVector(void *, HGJArray *) __asm__("FUN_00011070");
extern int A2DGPaint_create(int, int) __asm__("FUN_00011134");
extern int A2DGPaint_getType(void *) __asm__("FUN_000112a0");
extern int A2DGPath_create(int, int, int) __asm__("FUN_000112b0");
extern void A2DGPath_clear(void *) __asm__("FUN_000118b0");
extern int A2DGPath_getNumSegments(void *) __asm__("FUN_00011464");
extern int A2DGPath_getNumCoordinates(void *) __asm__("FUN_00011474");
extern void A2DGPath_modifyData(void *, int, int, HGJArray *, int) __asm__("FUN_000114a4");
extern void A2DGPath_appendData(void *, HGJArray *, HGJArray *) __asm__("FUN_000115f4");
extern void A2DGPath_getBoundingBox(void *, HGJArray *) __asm__("FUN_000118ec");
extern void A2DGPath_setImmutable(void *) __asm__("FUN_00011b28");
extern int A2DGPath_isMutable(void *) __asm__("FUN_00011b60");
extern float A2DGPath_getLength(void *) __asm__("FUN_000119a8");
extern void A2DGPath_getPointAndTangentOnPath(void *, float, HGJArray *, HGJArray *) __asm__("FUN_000119e4");
extern void A2DGPath_appendRectangle(void *, float, float, float, float) __asm__("FUN_00011d20");
extern void A2DGPath_appendRoundedRectangle(void *, float, float, float, float, float, float) __asm__("FUN_00011e14");
extern void A2DGPath_appendEllipse(void *, float, float, float, float) __asm__("FUN_00011c2c");
extern void A2DGPath_appendLine(void *, float, float, float, float) __asm__("FUN_00011f28");
extern void A2DGPath_appendPolygon(void *, HGJArray *, int) __asm__("FUN_00011fd0");
extern void A2DGRadialGradientPaint_setCenterPoint(void *, float, float) __asm__("FUN_00012154");
extern void A2DGRadialGradientPaint_setFocalPoint(void *, float, float) __asm__("FUN_000121c8");
extern void A2DGRadialGradientPaint_setRadius(void *, float) __asm__("FUN_00012240");
extern void A2DGRadialGradientPaint_getRadialParams(void *, HGJArray *) __asm__("FUN_000122ac");
extern void A2DGRadialGradientPaint_setRadialParams(void *, HGJArray *) __asm__("FUN_00012324");
extern void A2DGSolidPaint_setColor(void *, int) __asm__("FUN_0001239c");
extern int A2DGSolidPaint_getColor(void *) __asm__("FUN_000123d4");
extern int A2DGTransform_create(int) __asm__("FUN_00013690");
extern void A2DGTransform_set(void *, HGJArray *) __asm__("FUN_000137f4");
extern void A2DGTransform_getMatrix(void *, HGJArray *) __asm__("FUN_00013900");
extern void A2DGTransform_setIdentity(void *) __asm__("FUN_0001376c");
extern int A2DGTransform_isIdentity(void *) __asm__("FUN_000137e4");
extern void A2DGTransform_preMultiply(void *, void *) __asm__("FUN_000139f8");
extern void A2DGTransform_postMultiply(void *, void *) __asm__("FUN_00013a24");
extern int A2DGTransform_multiply(void *, void *) __asm__("FUN_00013a50");
extern void A2DGTransform_postTranslate(void *, float, float) __asm__("FUN_00013aa4");
extern void A2DGTransform_postRotate(void *, float) __asm__("FUN_00013b88");
extern void A2DGTransform_postScale(void *, float, float) __asm__("FUN_00013ccc");

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_GradientPaint_setStopList(JNIEnv *env, jclass cls, jint p0, jfloatArray p1, jintArray p2)
{
    HGJArray a1;
    HGJArray a2;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    a2.ctx = ctx;
    a2.env = env;
    a2.array = p2;
    a2.data = 0;
    hgjLock(ctx);
    A2DGGradientPaint_setStopList((void *)p0, p1 ? &a1 : 0, p2 ? &a2 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_GradientPaint_getNumStops(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGradientPaint_getNumStops((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_GradientPaint_adjustStop(JNIEnv *env, jclass cls, jint p0, jint p1, jfloat p2, jint p3)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGradientPaint_adjustStop((void *)p0, p1, p2, p3);
    hgjUnlock(ctx);
}

JNIEXPORT jfloat JNICALL Java_fi_hybrid_a2dg_GradientPaint_getStopOffset(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    jfloat r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGradientPaint_getStopOffset((void *)p0, p1);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_GradientPaint_getStopColor(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGradientPaint_getStopColor((void *)p0, p1);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_GradientPaint_setSpreadMethod(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGradientPaint_setSpreadMethod((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_GradientPaint_getSpreadMethod(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGradientPaint_getSpreadMethod((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_GradientPaint_setGradientTransform(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGradientPaint_setGradientTransform((void *)p0, (void *)p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_GradientPaint_getGradientTransform(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGradientPaint_getGradientTransform((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Graphics2D_create(JNIEnv *env, jclass cls, jint p0)
{
    jint r;

    hgjLock((void *)p0);
    r = A2DGGraphics2D_create(p0);
    hgjUnlock((void *)p0);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_getIntProperties(JNIEnv *env, jclass cls, jint p0, jintArray p1)
{
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    A2DGGraphics2D_getIntProperties((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_bindTarget(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_bindTarget((void *)p0, (void *)p1);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_releaseTarget(JNIEnv *env, jclass cls, jint p0)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_releaseTarget((void *)p0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_setPaint(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2)
{
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_setPaint((void *)p0, (void *)p1, p2);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_setFillRule(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_setFillRule((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Graphics2D_getFillRule(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGraphics2D_getFillRule((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_setStrokeWidth(JNIEnv *env, jclass cls, jint p0, jfloat p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_setStrokeWidth((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jfloat JNICALL Java_fi_hybrid_a2dg_Graphics2D_getStrokeWidth(JNIEnv *env, jclass cls, jint p0)
{
    jfloat r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGraphics2D_getStrokeWidth((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_setStrokeCapStyle(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_setStrokeCapStyle((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Graphics2D_getStrokeCapStyle(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGraphics2D_getStrokeCapStyle((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_setStrokeLineJoinStyle(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_setStrokeLineJoinStyle((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Graphics2D_getStrokeLineJoinStyle(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGraphics2D_getStrokeLineJoinStyle((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_setStrokeMiterLimit(JNIEnv *env, jclass cls, jint p0, jfloat p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_setStrokeMiterLimit((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jfloat JNICALL Java_fi_hybrid_a2dg_Graphics2D_getStrokeMiterLimit(JNIEnv *env, jclass cls, jint p0)
{
    jfloat r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGraphics2D_getStrokeMiterLimit((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Graphics2D_getPaint(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGraphics2D_getPaint((void *)p0, p1);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_setStrokeDashArray(JNIEnv *env, jclass cls, jint p0, jfloatArray p1)
{
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    A2DGGraphics2D_setStrokeDashArray((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_getStrokeDashArray(JNIEnv *env, jclass cls, jint p0, jfloatArray p1)
{
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    A2DGGraphics2D_getStrokeDashArray((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Graphics2D_getStrokeDashArrayLength(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGraphics2D_getStrokeDashArrayLength((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_setStrokeDashPhase(JNIEnv *env, jclass cls, jint p0, jfloat p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_setStrokeDashPhase((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jfloat JNICALL Java_fi_hybrid_a2dg_Graphics2D_getStrokeDashPhase(JNIEnv *env, jclass cls, jint p0)
{
    jfloat r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGraphics2D_getStrokeDashPhase((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_setRenderingQuality(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_setRenderingQuality((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Graphics2D_getRenderingQuality(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGraphics2D_getRenderingQuality((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_drawPath(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2)
{
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_drawPath((void *)p0, (void *)p1, p2);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_drawRect(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2, jint p3, jint p4, jint p5)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_drawRect((void *)p0, p1, p2, p3, p4, p5);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_clear(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_clear((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_clearRect(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2, jint p3, jint p4, jint p5)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_clearRect((void *)p0, p1, p2, p3, p4, p5);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_setClip(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2, jint p3, jint p4)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_setClip((void *)p0, p1, p2, p3, p4);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_getClip(JNIEnv *env, jclass cls, jint p0, jintArray p1)
{
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    A2DGGraphics2D_getClip((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_resetClip(JNIEnv *env, jclass cls, jint p0)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_resetClip((void *)p0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Graphics2D_setTransform(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGGraphics2D_setTransform((void *)p0, (void *)p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Graphics2D_getTransform(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGGraphics2D_getTransform((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_LinearGradientPaint_setGradientVector(JNIEnv *env, jclass cls, jint p0, jfloat p1, jfloat p2, jfloat p3, jfloat p4)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGLinearGradientPaint_setGradientVector((void *)p0, p1, p2, p3, p4);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_LinearGradientPaint_getGradientVector(JNIEnv *env, jclass cls, jint p0, jfloatArray p1)
{
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    A2DGLinearGradientPaint_getGradientVector((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Paint_create(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    jint r;

    hgjLock((void *)p0);
    r = A2DGPaint_create(p0, p1);
    hgjUnlock((void *)p0);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Paint_getType(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGPaint_getType((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Path_create(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2)
{
    jint r;

    hgjLock((void *)p2);
    r = A2DGPath_create(p0, p1, p2);
    hgjUnlock((void *)p2);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Path_clear(JNIEnv *env, jclass cls, jint p0)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGPath_clear((void *)p0);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Path_getNumSegments(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGPath_getNumSegments((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Path_getNumCoordinates(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGPath_getNumCoordinates((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Path_modifyData(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2, jfloatArray p3, jint p4)
{
    HGJArray a3;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a3.ctx = ctx;
    a3.env = env;
    a3.array = p3;
    a3.data = 0;
    hgjLock(ctx);
    A2DGPath_modifyData((void *)p0, p1, p2, p3 ? &a3 : 0, p4);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Path_appendData(JNIEnv *env, jclass cls, jint p0, jbyteArray p1, jfloatArray p2)
{
    HGJArray a1;
    HGJArray a2;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    a2.ctx = ctx;
    a2.env = env;
    a2.array = p2;
    a2.data = 0;
    hgjLock(ctx);
    A2DGPath_appendData((void *)p0, p1 ? &a1 : 0, p2 ? &a2 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Path_getBoundingBox(JNIEnv *env, jclass cls, jint p0, jfloatArray p1)
{
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    A2DGPath_getBoundingBox((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Path_setImmutable(JNIEnv *env, jclass cls, jint p0)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGPath_setImmutable((void *)p0);
    hgjUnlock(ctx);
}

JNIEXPORT jboolean JNICALL Java_fi_hybrid_a2dg_Path_isMutable(JNIEnv *env, jclass cls, jint p0)
{
    jboolean r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGPath_isMutable((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jfloat JNICALL Java_fi_hybrid_a2dg_Path_getLength(JNIEnv *env, jclass cls, jint p0)
{
    jfloat r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGPath_getLength((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Path_getPointAndTangentOnPath(JNIEnv *env, jclass cls, jint p0, jfloat p1, jfloatArray p2, jfloatArray p3)
{
    HGJArray a2;
    HGJArray a3;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a2.ctx = ctx;
    a2.env = env;
    a2.array = p2;
    a2.data = 0;
    a3.ctx = ctx;
    a3.env = env;
    a3.array = p3;
    a3.data = 0;
    hgjLock(ctx);
    A2DGPath_getPointAndTangentOnPath((void *)p0, p1, p2 ? &a2 : 0, p3 ? &a3 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Path_appendRectangle(JNIEnv *env, jclass cls, jint p0, jfloat p1, jfloat p2, jfloat p3, jfloat p4)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGPath_appendRectangle((void *)p0, p1, p2, p3, p4);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Path_appendRoundedRectangle(JNIEnv *env, jclass cls, jint p0, jfloat p1, jfloat p2, jfloat p3, jfloat p4, jfloat p5, jfloat p6)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGPath_appendRoundedRectangle((void *)p0, p1, p2, p3, p4, p5, p6);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Path_appendEllipse(JNIEnv *env, jclass cls, jint p0, jfloat p1, jfloat p2, jfloat p3, jfloat p4)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGPath_appendEllipse((void *)p0, p1, p2, p3, p4);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Path_appendLine(JNIEnv *env, jclass cls, jint p0, jfloat p1, jfloat p2, jfloat p3, jfloat p4)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGPath_appendLine((void *)p0, p1, p2, p3, p4);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Path_appendPolygon(JNIEnv *env, jclass cls, jint p0, jfloatArray p1, jboolean p2)
{
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    A2DGPath_appendPolygon((void *)p0, p1 ? &a1 : 0, p2);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_RadialGradientPaint_setCenterPoint(JNIEnv *env, jclass cls, jint p0, jfloat p1, jfloat p2)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGRadialGradientPaint_setCenterPoint((void *)p0, p1, p2);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_RadialGradientPaint_setFocalPoint(JNIEnv *env, jclass cls, jint p0, jfloat p1, jfloat p2)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGRadialGradientPaint_setFocalPoint((void *)p0, p1, p2);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_RadialGradientPaint_setRadius(JNIEnv *env, jclass cls, jint p0, jfloat p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGRadialGradientPaint_setRadius((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_RadialGradientPaint_getRadialParams(JNIEnv *env, jclass cls, jint p0, jfloatArray p1)
{
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    A2DGRadialGradientPaint_getRadialParams((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_RadialGradientPaint_setRadialParams(JNIEnv *env, jclass cls, jint p0, jfloatArray p1)
{
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    A2DGRadialGradientPaint_setRadialParams((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_SolidPaint_setColor(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGSolidPaint_setColor((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_SolidPaint_getColor(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGSolidPaint_getColor((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Transform_create(JNIEnv *env, jclass cls, jint p0)
{
    jint r;

    hgjLock((void *)p0);
    r = A2DGTransform_create(p0);
    hgjUnlock((void *)p0);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Transform_set(JNIEnv *env, jclass cls, jint p0, jfloatArray p1)
{
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    A2DGTransform_set((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Transform_getMatrix(JNIEnv *env, jclass cls, jint p0, jfloatArray p1)
{
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    A2DGTransform_getMatrix((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Transform_setIdentity(JNIEnv *env, jclass cls, jint p0)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGTransform_setIdentity((void *)p0);
    hgjUnlock(ctx);
}

JNIEXPORT jboolean JNICALL Java_fi_hybrid_a2dg_Transform_isIdentity(JNIEnv *env, jclass cls, jint p0)
{
    jboolean r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGTransform_isIdentity((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Transform_preMultiply(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGTransform_preMultiply((void *)p0, (void *)p1);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Transform_postMultiply(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGTransform_postMultiply((void *)p0, (void *)p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_a2dg_Transform_multiply(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    jint r;
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = A2DGTransform_multiply((void *)p0, (void *)p1);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Transform_postTranslate(JNIEnv *env, jclass cls, jint p0, jfloat p1, jfloat p2)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGTransform_postTranslate((void *)p0, p1, p2);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Transform_postRotate(JNIEnv *env, jclass cls, jint p0, jfloat p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGTransform_postRotate((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_a2dg_Transform_postScale(JNIEnv *env, jclass cls, jint p0, jfloat p1, jfloat p2)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    A2DGTransform_postScale((void *)p0, p1, p2);
    hgjUnlock(ctx);
}
