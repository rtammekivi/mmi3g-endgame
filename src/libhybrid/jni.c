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


extern int HWGBitmap_processImageStream(void *, HGJArray *, int) __asm__("FUN_00014d98");
extern int HWGBitmap_setTextureBuffer(void *, HGJArray *) __asm__("FUN_00014f48");
extern int HWGBitmap_getTextureBuffer(void *, HGJArray *) __asm__("FUN_00015018");
extern int HWGComposite_addDrawable(void *, void *, int) __asm__("FUN_000154a4");
extern int HWGComposite_removeDrawable(void *, void *) __asm__("FUN_000156bc");
extern void HWGComposite_clearDrawables(void *) __asm__("FUN_00015764");
extern int HWGComposite_getNumDrawables(void *) __asm__("FUN_00015844");
extern void HWGComposite_getDrawableHandles(void *, HGJArray *) __asm__("FUN_00015854");
extern void HWGComposite_setMask(void *, void *) __asm__("FUN_000158e0");
extern void HWGContextImpl_initBitmapPool(void *, int, int, int, int, int) __asm__("FUN_00015d64");
extern void HWGContextImpl_printPoolStats(void *) __asm__("FUN_00015d38");
extern int HWGContextImpl_createComposite(void *, int, int) __asm__("FUN_00016204");
extern int HWGContextImpl_createEmptyBitmap(void *, int, int, int) __asm__("FUN_00015f70");
extern int HWGContextImpl_createBitmapFromFile(void *, int, HGJString *, int) __asm__("FUN_00015ff0");
extern int HWGContextImpl_createBitmapFromResource(void *, int, int, int) __asm__("FUN_000160b0");
extern int HWGContextImpl_createBitmapFromStream(void *, int, int) __asm__("FUN_00016130");
extern int HWGContextImpl_createUninitializedBitmap(void *, int, int) __asm__("FUN_000161a8");
extern int HWGContextImpl_createTextElementString(void *, void *, HGJString *, int) __asm__("FUN_00016254");
extern int HWGContextImpl_createTextElementArray(void *, void *, HGJArray *, int, int, int) __asm__("FUN_00016300");
extern void HWGContextImpl_clear(void *, int) __asm__("FUN_000163b0");
extern void HWGContextImpl_draw(void *, void *) __asm__("FUN_000163ec");
extern void HWGContextImpl_readPixels(void *, HGJArray *) __asm__("FUN_000164f4");
extern int HWGContextImpl_checkIsCurrent(void *) __asm__("FUN_00015b28");
extern int HWGContextImpl_allocatedVidMem(void *) __asm__("FUN_000165d4");
extern void HWGDrawable_setPosition(void *, int, int) __asm__("FUN_00016800");
extern void HWGDrawable_getPosition(void *, HGJArray *) __asm__("FUN_0001681c");
extern void HWGDrawable_setScale(void *, float, float) __asm__("FUN_00016884");
extern void HWGDrawable_getScale(void *, HGJArray *) __asm__("FUN_000168e0");
extern void HWGDrawable_setRotation(void *, float, int, int) __asm__("FUN_00016974");
extern float HWGDrawable_getRotationParams(void *, HGJArray *) __asm__("FUN_000169f0");
extern void HWGDrawable_setOpacity(void *, float) __asm__("FUN_00016a64");
extern float HWGDrawable_getOpacity(void *) __asm__("FUN_00016ac0");
extern void HWGDrawable_setShadowIntensity(void *, float) __asm__("FUN_00018414");
extern float HWGDrawable_getShadowIntensity(void *) __asm__("FUN_0001848c");
extern void HWGDrawable_setShadowColor(void *, int) __asm__("FUN_000183d4");
extern int HWGDrawable_getShadowColor(void *) __asm__("FUN_00018404");
extern void HWGDrawable_enableShadow(void *, int) __asm__("FUN_00018504");
extern void HWGDrawable_setShadowOffset(void *, float, float) __asm__("FUN_0001849c");
extern void HWGDrawable_setFadeOutRamp(void *, int, int) __asm__("FUN_0001853e");
extern void HWGDrawable_enableFade(void *, int) __asm__("FUN_000185a2");
extern int HWGFont_getSize(void *) __asm__("FUN_00018a18");
extern int HWGFont_getFamilyName(void *, HGJArray *) __asm__("FUN_00018a28");
extern int HWGFont_getStyle(void *) __asm__("FUN_00018ad8");
extern int HWGFont_charWidth(void *, jchar) __asm__("FUN_00018b04");
extern int HWGFont_charsWidth(void *, HGJArray *, int, int) __asm__("FUN_00018b9c");
extern int HWGFont_stringWidth(void *, HGJString *) __asm__("FUN_00018d4c");
extern int HWGFont_getAscent(void *) __asm__("FUN_00018eb8");
extern int HWGFont_getDescent(void *) __asm__("FUN_00018ec6");
extern int HWGFont_getHeight(void *) __asm__("FUN_00018ed4");
extern int HWGFont_getLeading(void *) __asm__("FUN_00018ee2");
extern int HWGFont_getMaxAscent(void *) __asm__("FUN_00018ef0");
extern int HWGFont_getMaxDescent(void *) __asm__("FUN_00018efe");
extern int HWGFont_getMaxAdvance(void *) __asm__("FUN_00018f0c");
extern int HWGLoadQueue_createBatch(void *, int) __asm__("FUN_00019e14");
extern void HWGLoadQueue_destroyBatch(void *, void *) __asm__("FUN_00019e5c");
extern void HWGLoadQueue_enqueueBatch(void *, void *) __asm__("FUN_00019f10");
extern void HWGLoadQueueBatch_acquireAllBitmaps(void *) __asm__("FUN_00013fb4");
extern void HWGLoadQueueBatch_acquireBitmap(void *, int) __asm__("FUN_00014034");
extern int HWGLoadQueueBatch_isAllCompleted(void *) __asm__("FUN_00014226");
extern int HWGLoadQueueBatch_isCompleted(void *, int) __asm__("FUN_00014238");
extern void HWGLoadQueueBatch_push(void *, void *, HGJString *) __asm__("FUN_00014444");
extern void HWGPlatform_addFontPath(int, HGJString *, int) __asm__("FUN_0001a338");
extern void HWGPlatform_checkLibraryVersion(int, HGJString *) __asm__("FUN_0001a184");
extern int HWGPlatform_createPathList(int) __asm__("FUN_0001a284");
extern int HWGPlatform_create(int, int) __asm__("FUN_0001a424");
extern int HWGPlatform_getLoadQueue(void *) __asm__("FUN_0001ab46");
extern int HWGPlatform_getDisplay(void *, int) __asm__("FUN_0001a71c");
extern void HWGPlatform_deinitDisplays(void *) __asm__("FUN_0001a614");
extern int HWGPlatform_createContext(void *, void *) __asm__("FUN_0001a7b0");
extern int HWGPlatform_createWindowSurface(void *, void *, int) __asm__("FUN_0001a7dc");
extern void HWGPlatform_makeCurrent(void *, void *, void *) __asm__("FUN_0001a808");
extern void HWGPlatform_swapBuffers(void *, void *) __asm__("FUN_0001a918");
extern int HWGPlatformSurfaceImpl_getWidth(void *) __asm__("FUN_0001ac84");
extern int HWGPlatformSurfaceImpl_getHeight(void *) __asm__("FUN_0001acb4");
extern void HWGTextElement_setFont(void *, void *) __asm__("FUN_0001b350");
extern int HWGTextElement_getFont(void *) __asm__("FUN_0001b484");
extern void HWGTextElement_setStringFromString(void *, HGJString *) __asm__("FUN_0001afd8");
extern void HWGTextElement_setStringFromArray(void *, HGJArray *, int, int) __asm__("FUN_0001b16c");
extern void HWGTextElement_setColor(void *, int) __asm__("FUN_0001b328");
extern int HWGTextElement_getColor(void *) __asm__("FUN_0001b340");
extern void HWGTextElement_setBaselinePos(void *, int, int) __asm__("FUN_0001b494");
extern int HWGTextElement_getWidth(void *) __asm__("FUN_0001b4b8");

JNIEXPORT jboolean JNICALL Java_fi_hybrid_hwg_Bitmap_isMutable(JNIEnv *env, jclass cls, jint p0)
{
    jboolean r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = hwgDrawableHasFlag((HWGDrawable *)p0, 0x40);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Bitmap_getFormat(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = ((HWGBitmap *)p0)->format;
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Bitmap_getWidth(JNIEnv *env, jobject obj, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = ((HWGDrawable *)p0)->width;
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Bitmap_getHeight(JNIEnv *env, jobject obj, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = ((HWGDrawable *)p0)->height;
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Bitmap_setModulateColor(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    ((HWGDrawable *)p0)->color = p1;
    hwgDrawableInvalidate((HWGDrawable *)p0);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Bitmap_getModulateColor(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = ((HWGDrawable *)p0)->color;
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jboolean JNICALL Java_fi_hybrid_hwg_Bitmap_processImageStream(JNIEnv *env, jclass cls, jint p0, jbyteArray p1, jint p2)
{
    jboolean r;
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    r = HWGBitmap_processImageStream((void *)p0, p1 ? &a1 : 0, p2);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jboolean JNICALL Java_fi_hybrid_hwg_Bitmap_setTextureBuffer(JNIEnv *env, jclass cls, jint p0, jintArray p1)
{
    jboolean r;
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    r = HWGBitmap_setTextureBuffer((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jboolean JNICALL Java_fi_hybrid_hwg_Bitmap_getTextureBuffer(JNIEnv *env, jclass cls, jint p0, jintArray p1)
{
    jboolean r;
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    r = HWGBitmap_getTextureBuffer((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Composite_getWidth(JNIEnv *env, jobject obj, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = ((HWGDrawable *)p0)->width;
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Composite_getHeight(JNIEnv *env, jobject obj, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = ((HWGDrawable *)p0)->height;
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jboolean JNICALL Java_fi_hybrid_hwg_Composite_addDrawable(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2)
{
    jboolean r;
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGComposite_addDrawable((void *)p0, (void *)p1, p2);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jboolean JNICALL Java_fi_hybrid_hwg_Composite_removeDrawable(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    jboolean r;
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGComposite_removeDrawable((void *)p0, (void *)p1);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Composite_clearDrawables(JNIEnv *env, jclass cls, jint p0)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGComposite_clearDrawables((void *)p0);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Composite_getNumDrawables(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGComposite_getNumDrawables((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Composite_getDrawableHandles(JNIEnv *env, jclass cls, jint p0, jintArray p1)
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
    HWGComposite_getDrawableHandles((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Composite_setMask(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGComposite_setMask((void *)p0, (void *)p1);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Composite_setGroupOpacityModeEnabled(JNIEnv *env, jclass cls, jint p0, jboolean p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    hwgDrawableSetFlag((HWGDrawable *)p0, 0x10, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jboolean JNICALL Java_fi_hybrid_hwg_Composite_isGroupOpacityModeEnabled(JNIEnv *env, jobject obj, jint p0)
{
    jboolean r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = hwgDrawableHasFlag((HWGDrawable *)p0, 0x10);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_ContextImpl_initBitmapPool(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2, jint p3, jint p4, jint p5)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGContextImpl_initBitmapPool((void *)p0, p1, p2, p3, p4, p5);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_ContextImpl_printPoolStats(JNIEnv *env, jclass cls, jint p0)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGContextImpl_printPoolStats((void *)p0);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_ContextImpl_createComposite(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGContextImpl_createComposite((void *)p0, p1, p2);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_ContextImpl_createEmptyBitmap(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2, jint p3)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGContextImpl_createEmptyBitmap((void *)p0, p1, p2, p3);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_ContextImpl_createBitmapFromFile(JNIEnv *env, jclass cls, jint p0, jint p1, jstring p2, jboolean p3)
{
    jint r;
    HGJString a2;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    a2.ctx = ctx;
    a2.env = env;
    a2.string = p2;
    a2.chars = 0;
    a2.utf = 0;
    hgjLock(ctx);
    r = HWGContextImpl_createBitmapFromFile((void *)p0, p1, p2 ? &a2 : 0, p3);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_ContextImpl_createBitmapFromResource(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2, jboolean p3)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGContextImpl_createBitmapFromResource((void *)p0, p1, p2, p3);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_ContextImpl_createBitmapFromStream(JNIEnv *env, jclass cls, jint p0, jint p1, jboolean p2)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGContextImpl_createBitmapFromStream((void *)p0, p1, p2);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_ContextImpl_createUninitializedBitmap(JNIEnv *env, jclass cls, jint p0, jint p1, jboolean p2)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGContextImpl_createUninitializedBitmap((void *)p0, p1, p2);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_ContextImpl_createTextElementString(JNIEnv *env, jclass cls, jint p0, jint p1, jstring p2, jint p3)
{
    jint r;
    HGJString a2;
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return 0;
    ctx = *(void **)p0;
    a2.ctx = ctx;
    a2.env = env;
    a2.string = p2;
    a2.chars = 0;
    a2.utf = 0;
    hgjLock(ctx);
    r = HWGContextImpl_createTextElementString((void *)p0, (void *)p1, p2 ? &a2 : 0, p3);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_ContextImpl_createTextElementArray(JNIEnv *env, jclass cls, jint p0, jint p1, jcharArray p2, jint p3, jint p4, jint p5)
{
    jint r;
    HGJArray a2;
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return 0;
    ctx = *(void **)p0;
    a2.ctx = ctx;
    a2.env = env;
    a2.array = p2;
    a2.data = 0;
    hgjLock(ctx);
    r = HWGContextImpl_createTextElementArray((void *)p0, (void *)p1, p2 ? &a2 : 0, p3, p4, p5);
    hgjUnlock(ctx);
    return r;
}

extern int HWGContextImpl_createFont(void *, HGJString *, int, int) __asm__("FUN_00015e98");

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_ContextImpl_createFont(JNIEnv *env, jclass cls, jint p0, jstring p1, jint p2, jint p3)
{
    jint r;
    HGJString a1;
    void *ctx;

    if (p0 == -1)
        return 0;
    hwgFontStyle = p3;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.string = p1;
    a1.chars = 0;
    a1.utf = 0;
    hgjLock(ctx);
    r = HWGContextImpl_createFont((void *)p0, p1 ? &a1 : 0, p2, p3);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_ContextImpl_clear(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGContextImpl_clear((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_ContextImpl_draw(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGContextImpl_draw((void *)p0, (void *)p1);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_ContextImpl_readPixels(JNIEnv *env, jclass cls, jint p0, jintArray p1)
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
    HWGContextImpl_readPixels((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT jboolean JNICALL Java_fi_hybrid_hwg_ContextImpl_checkIsCurrent(JNIEnv *env, jclass cls, jint p0)
{
    jboolean r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGContextImpl_checkIsCurrent((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_ContextImpl_allocatedVidMem(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGContextImpl_allocatedVidMem((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Drawable_setPosition(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGDrawable_setPosition((void *)p0, p1, p2);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Drawable_getPosition(JNIEnv *env, jclass cls, jint p0, jintArray p1)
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
    HWGDrawable_getPosition((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Drawable_setScale(JNIEnv *env, jclass cls, jint p0, jfloat p1, jfloat p2)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGDrawable_setScale((void *)p0, p1, p2);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Drawable_getScale(JNIEnv *env, jclass cls, jint p0, jfloatArray p1)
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
    HWGDrawable_getScale((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Drawable_setRotation(JNIEnv *env, jclass cls, jint p0, jfloat p1, jint p2, jint p3)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGDrawable_setRotation((void *)p0, p1, p2, p3);
    hgjUnlock(ctx);
}

JNIEXPORT jfloat JNICALL Java_fi_hybrid_hwg_Drawable_getRotationParams(JNIEnv *env, jclass cls, jint p0, jintArray p1)
{
    jfloat r;
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    r = HWGDrawable_getRotationParams((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Drawable_setOpacity(JNIEnv *env, jclass cls, jint p0, jfloat p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGDrawable_setOpacity((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jfloat JNICALL Java_fi_hybrid_hwg_Drawable_getOpacity(JNIEnv *env, jclass cls, jint p0)
{
    jfloat r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGDrawable_getOpacity((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Drawable_setShadowIntensity(JNIEnv *env, jclass cls, jint p0, jfloat p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGDrawable_setShadowIntensity((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jfloat JNICALL Java_fi_hybrid_hwg_Drawable_getShadowIntensity(JNIEnv *env, jclass cls, jint p0)
{
    jfloat r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGDrawable_getShadowIntensity((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Drawable_setShadowColor(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGDrawable_setShadowColor((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Drawable_getShadowColor(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGDrawable_getShadowColor((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Drawable_enableShadow(JNIEnv *env, jclass cls, jint p0, jboolean p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGDrawable_enableShadow((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Drawable_setShadowOffset(JNIEnv *env, jclass cls, jint p0, jfloat p1, jfloat p2)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGDrawable_setShadowOffset((void *)p0, p1, p2);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Drawable_setFadeOutRamp(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGDrawable_setFadeOutRamp((void *)p0, p1, p2);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Drawable_enableFade(JNIEnv *env, jclass cls, jint p0, jboolean p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGDrawable_enableFade((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Font_getSize(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGFont_getSize((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Font_getFamilyName(JNIEnv *env, jclass cls, jint p0, jcharArray p1)
{
    jint r;
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    r = HWGFont_getFamilyName((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Font_getStyle(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGFont_getStyle((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Font_charWidth(JNIEnv *env, jclass cls, jint p0, jchar p1)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGFont_charWidth((void *)p0, p1);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Font_charsWidth(JNIEnv *env, jclass cls, jint p0, jcharArray p1, jint p2, jint p3)
{
    jint r;
    HGJArray a1;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    hgjLock(ctx);
    r = HWGFont_charsWidth((void *)p0, p1 ? &a1 : 0, p2, p3);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Font_stringWidth(JNIEnv *env, jclass cls, jint p0, jstring p1)
{
    jint r;
    HGJString a1;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.string = p1;
    a1.chars = 0;
    a1.utf = 0;
    hgjLock(ctx);
    r = HWGFont_stringWidth((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Font_getAscent(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGFont_getAscent((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Font_getDescent(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGFont_getDescent((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Font_getHeight(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGFont_getHeight((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Font_getLeading(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGFont_getLeading((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Font_getMaxAscent(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGFont_getMaxAscent((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Font_getMaxDescent(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGFont_getMaxDescent((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Font_getMaxAdvance(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGFont_getMaxAdvance((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_LoadQueue_createBatch(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGLoadQueue_createBatch((void *)p0, p1);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_LoadQueue_destroyBatch(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGLoadQueue_destroyBatch((void *)p0, (void *)p1);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_LoadQueue_enqueueBatch(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGLoadQueue_enqueueBatch((void *)p0, (void *)p1);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_LoadQueue_00024Batch_acquireAllBitmaps(JNIEnv *env, jclass cls, jint p0)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGLoadQueueBatch_acquireAllBitmaps((void *)p0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_LoadQueue_00024Batch_acquireBitmap(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGLoadQueueBatch_acquireBitmap((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jboolean JNICALL Java_fi_hybrid_hwg_LoadQueue_00024Batch_isAllCompleted(JNIEnv *env, jclass cls, jint p0)
{
    jboolean r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGLoadQueueBatch_isAllCompleted((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jboolean JNICALL Java_fi_hybrid_hwg_LoadQueue_00024Batch_isCompleted(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    jboolean r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGLoadQueueBatch_isCompleted((void *)p0, p1);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_LoadQueue_00024Batch_push(JNIEnv *env, jclass cls, jint p0, jint p1, jstring p2)
{
    HGJString a2;
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    a2.ctx = ctx;
    a2.env = env;
    a2.string = p2;
    a2.chars = 0;
    a2.utf = 0;
    hgjLock(ctx);
    HWGLoadQueueBatch_push((void *)p0, (void *)p1, p2 ? &a2 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Platform_addFontPath(JNIEnv *env, jclass cls, jint p0, jstring p1, jint p2)
{
    HGJString a1;
    void *ctx;

    ctx = (void *)p2;
    a1.ctx = ctx;
    a1.env = env;
    a1.string = p1;
    a1.chars = 0;
    a1.utf = 0;
    hgjLock(ctx);
    HWGPlatform_addFontPath(p0, p1 ? &a1 : 0, p2);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Platform_checkLibraryVersion(JNIEnv *env, jclass cls, jint p0, jstring p1)
{
    HGJString a1;
    void *ctx;

    ctx = (void *)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.string = p1;
    a1.chars = 0;
    a1.utf = 0;
    hgjLock(ctx);
    HWGPlatform_checkLibraryVersion(p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Platform_createPathList(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    ctx = (void *)p0;
    hgjLock(ctx);
    r = HWGPlatform_createPathList(p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Platform_create(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    jint r;
    void *ctx;

    ctx = (void *)p0;
    hgjLock(ctx);
    r = HWGPlatform_create(p0, p1);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Platform_getLoadQueue(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGPlatform_getLoadQueue((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Platform_getDisplay(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGPlatform_getDisplay((void *)p0, p1);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Platform_deinitDisplays(JNIEnv *env, jclass cls, jint p0)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGPlatform_deinitDisplays((void *)p0);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Platform_createContext(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    jint r;
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGPlatform_createContext((void *)p0, (void *)p1);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Platform_createWindowSurface(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2)
{
    jint r;
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGPlatform_createWindowSurface((void *)p0, (void *)p1, p2);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Platform_makeCurrent(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2)
{
    void *ctx;

    if (p0 == -1 || p1 == -1 || p2 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGPlatform_makeCurrent((void *)p0, (void *)p1, (void *)p2);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Platform_swapBuffers(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGPlatform_swapBuffers((void *)p0, (void *)p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Platform_00024SurfaceImpl_getWidth(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGPlatformSurfaceImpl_getWidth((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_Platform_00024SurfaceImpl_getHeight(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGPlatformSurfaceImpl_getHeight((void *)p0);
    hgjUnlock(ctx);
    return r;
}

extern void hgjThrow(void *ctx, int type, const char *msg) __asm__("FUN_0001cda8");
extern void HWGResource_destroy(void *) __asm__("FUN_0001d9c4");

static __inline__ void hwgResourceDispose(HWGDrawable *r)
{
    void *c = r->ctx;

    if (r->refs != 0)
        hgjThrow(c, 6, "Resource still referenced");
    else
        HWGResource_destroy(r);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_Resource_dispose(JNIEnv *env, jclass cls, jint p0)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    hwgResourceDispose((HWGDrawable *)p0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_TextElement_setFont(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1 || p1 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGTextElement_setFont((void *)p0, (void *)p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_TextElement_getFont(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGTextElement_getFont((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_TextElement_setStringFromString(JNIEnv *env, jclass cls, jint p0, jstring p1)
{
    HGJString a1;
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    a1.ctx = ctx;
    a1.env = env;
    a1.string = p1;
    a1.chars = 0;
    a1.utf = 0;
    hgjLock(ctx);
    HWGTextElement_setStringFromString((void *)p0, p1 ? &a1 : 0);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_TextElement_setStringFromArray(JNIEnv *env, jclass cls, jint p0, jcharArray p1, jint p2, jint p3)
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
    HWGTextElement_setStringFromArray((void *)p0, p1 ? &a1 : 0, p2, p3);
    hgjUnlock(ctx);
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_TextElement_setColor(JNIEnv *env, jclass cls, jint p0, jint p1)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGTextElement_setColor((void *)p0, p1);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_TextElement_getColor(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGTextElement_getColor((void *)p0);
    hgjUnlock(ctx);
    return r;
}

JNIEXPORT void JNICALL Java_fi_hybrid_hwg_TextElement_setBaselinePos(JNIEnv *env, jclass cls, jint p0, jint p1, jint p2)
{
    void *ctx;

    if (p0 == -1)
        return;
    ctx = *(void **)p0;
    hgjLock(ctx);
    HWGTextElement_setBaselinePos((void *)p0, p1, p2);
    hgjUnlock(ctx);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_hwg_TextElement_getWidth(JNIEnv *env, jclass cls, jint p0)
{
    jint r;
    void *ctx;

    if (p0 == -1)
        return 0;
    ctx = *(void **)p0;
    hgjLock(ctx);
    r = HWGTextElement_getWidth((void *)p0);
    hgjUnlock(ctx);
    return r;
}


extern void hgjFree(void *ctx, void *p) __asm__("FUN_0001cc04");
extern void *hgjStringDecode(int enc, int arg, const char *s, const char *e, int len, void *ctx) __asm__("FUN_0001e680");

int hgjArrayLength(HGJArray *a)
{
    return (*a->env)->GetArrayLength(a->env, a->array);
}

#define GET(name, fn, t, ty, wr) \
void *name(HGJArray *a, int i) \
{ \
    a->data = (*a->env)->fn(a->env, a->array, 0); \
    if (a->data == 0) \
        return 0; \
    a->type = ty; \
    a->write = wr; \
    return (t *)a->data + i; \
}

GET(hgjArrayBytes, GetByteArrayElements, jbyte, 0, 0)
GET(hgjArrayBytesRW, GetByteArrayElements, jbyte, 0, 1)
GET(hgjArrayShorts, GetShortArrayElements, jshort, 1, 0)
GET(hgjArrayShortsRW, GetShortArrayElements, jshort, 1, 1)
GET(hgjArrayInts, GetIntArrayElements, jint, 2, 0)
GET(hgjArrayIntsRW, GetIntArrayElements, jint, 2, 1)
GET(hgjArrayIntsRW2, GetIntArrayElements, jint, 2, 1)
GET(hgjArrayFloats, GetFloatArrayElements, jfloat, 3, 0)
GET(hgjArrayFloatsRW, GetFloatArrayElements, jfloat, 3, 1)
GET(hgjArrayFloatsRW2, GetFloatArrayElements, jfloat, 3, 1)

void hgjArrayRelease(HGJArray *a)
{
    switch (a->type) {
    case 0:
        (*a->env)->ReleaseByteArrayElements(a->env, a->array, a->data, a->write ? 0 : JNI_ABORT);
        break;
    case 1:
        (*a->env)->ReleaseShortArrayElements(a->env, a->array, a->data, a->write ? 0 : JNI_ABORT);
        break;
    case 2:
        (*a->env)->ReleaseIntArrayElements(a->env, a->array, a->data, a->write ? 0 : JNI_ABORT);
        break;
    case 3:
        (*a->env)->ReleaseFloatArrayElements(a->env, a->array, a->data, a->write ? 0 : JNI_ABORT);
        break;
    }
    a->data = 0;
}

void *hgjStringUTF(HGJString *s, int len, int arg)
{
    const char *utf;

    utf = (*s->env)->GetStringUTFChars(s->env, s->string, 0);
    if (utf == 0)
        return 0;
    s->utf = hgjStringDecode(3, arg, utf, utf + (*s->env)->GetStringUTFLength(s->env, s->string), len, s->ctx);
    (*s->env)->ReleaseStringUTFChars(s->env, s->string, utf);
    return (void *)s->utf;
}

void *hgjStringUTFDefault(HGJString *s)
{
    return hgjStringUTF(s, 0, 0);
}

const jchar *hgjStringChars(HGJString *s, const jchar **end)
{
    s->chars = (*s->env)->GetStringChars(s->env, s->string, 0);
    s->unk14 = 1;
    *end = s->chars + (*s->env)->GetStringLength(s->env, s->string);
    return s->chars;
}

void hgjStringRelease(HGJString *s)
{
    if (s->chars != 0) {
        if (s->unk14 != 0)
            (*s->env)->ReleaseStringChars(s->env, s->string, s->chars);
        else
            (*s->env)->ReleaseStringUTFChars(s->env, s->string, (const char *)s->chars);
        s->chars = 0;
    }
    if (s->utf != 0) {
        hgjFree(s->ctx, (void *)s->utf);
        s->utf = 0;
    }
}


extern int hgVersion(void) __asm__("FUN_0001c9d4");
extern int hgContextCreate(void) __asm__("FUN_0001c7b4");
extern jboolean hgSetMallocFailPattern(void *ctx, HGJArray *a) __asm__("FUN_0001ccb4");
extern int hgCanFetchCmds(void *ctx) __asm__("FUN_0001d190");
extern int hgFetchCmds(void *ctx, HGJArray *a, int n, int flags) __asm__("FUN_0001d22c");
extern int hgGetExceptionType(void *ctx) __asm__("FUN_0001ce70");
extern int hgGetExceptionMessageSize(void *ctx) __asm__("FUN_0001cf24");
extern jboolean hgGetExceptionMessage(void *ctx, HGJArray *a) __asm__("FUN_0001ce80");
extern int hgGetExceptionDetails(void *ctx) __asm__("FUN_0001cf32");
extern void hgNativeProxyFinalize(int h) __asm__("FUN_0001cb00");

JNIEXPORT jboolean JNICALL Java_fi_hybrid_commons_HGContext_getVersion(JNIEnv *env, jclass cls, jint p0, jintArray p1)
{
    jint *v;

    if (hgVersion() != p0)
        return 0;
    v = (*env)->GetIntArrayElements(env, p1, 0);
    if (v == 0)
        return 0;
    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    (*env)->ReleaseIntArrayElements(env, p1, v, 0);
    return 1;
}

JNIEXPORT jint JNICALL Java_fi_hybrid_commons_HGContext_create(JNIEnv *env, jclass cls)
{
    return hgContextCreate();
}

JNIEXPORT jboolean JNICALL Java_fi_hybrid_commons_HGContext_setMallocFailPattern(JNIEnv *env, jclass cls, jint p0, jintArray p1)
{
    HGJArray a1;

    a1.ctx = (void *)p0;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    return hgSetMallocFailPattern((void *)p0, p1 ? &a1 : 0);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_commons_HGContext_fetchCmds(JNIEnv *env, jclass cls, jint p0, jintArray p1, jint p2, jint p3)
{
    HGJArray a1;
    void *ctx = (void *)p0;

    if (!hgCanFetchCmds(ctx))
        return 0;
    a1.ctx = ctx;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    return hgFetchCmds(ctx, p1 ? &a1 : 0, p2, p3);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_commons_HGContext_getExceptionType(JNIEnv *env, jclass cls, jint p0)
{
    return hgGetExceptionType((void *)p0);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_commons_HGContext_getExceptionMessageSize(JNIEnv *env, jclass cls, jint p0)
{
    return hgGetExceptionMessageSize((void *)p0);
}

JNIEXPORT jboolean JNICALL Java_fi_hybrid_commons_HGContext_getExceptionMessage(JNIEnv *env, jclass cls, jint p0, jbyteArray p1)
{
    HGJArray a1;

    a1.ctx = (void *)p0;
    a1.env = env;
    a1.array = p1;
    a1.data = 0;
    return hgGetExceptionMessage((void *)p0, p1 ? &a1 : 0);
}

JNIEXPORT jint JNICALL Java_fi_hybrid_commons_HGContext_getExceptionDetails(JNIEnv *env, jclass cls, jint p0)
{
    return hgGetExceptionDetails((void *)p0);
}

JNIEXPORT void JNICALL Java_fi_hybrid_commons_NativeProxy_doFinalize(JNIEnv *env, jclass cls, jint p0)
{
    if (p0 != 0 && p0 != -1)
        hgNativeProxyFinalize(p0);
}
