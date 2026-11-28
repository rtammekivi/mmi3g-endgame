#include "hgj.h"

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
