#ifndef HGJ_H
#define HGJ_H

#include <jni.h>

typedef struct HGJArray {
    void *ctx;
    JNIEnv *env;
    jarray array;
    void *data;
    int type;
    int write;
} HGJArray;

typedef struct HGJString {
    void *ctx;
    JNIEnv *env;
    jstring string;
    const jchar *chars;
    const char *utf;
    int unk14;
} HGJString;

typedef struct HWGDrawable {
    void *ctx;
    int unk04;
    int refs;
    struct HWGContextImpl *context;
    int unk10[2];
    int width;
    int height;
    int unk20;
    int color;
    float scaleX;
    float scaleY;
    float rotation;
    int unk34[2];
    int flags;
} HWGDrawable;

typedef struct HWGBitmap {
    HWGDrawable base;
    int unk40[15];
    int format;
} HWGBitmap;

extern int hwgFontStyle __asm__("d_0004b944");

extern void hgjLock(void *ctx) __asm__("FUN_0001ca9c");
extern void hgjUnlock(void *ctx) __asm__("FUN_0001cad8");

static __inline__ void hwgDrawableInvalidate(HWGDrawable *d)
{
    d->flags |= 0x100;
}

static __inline__ jboolean hwgDrawableHasFlag(HWGDrawable *d, int f)
{
    return (d->flags & f) ? JNI_TRUE : JNI_FALSE;
}

static __inline__ void hwgDrawableSetFlag(HWGDrawable *d, int f, int on)
{
    if (on)
        d->flags |= f;
    else
        d->flags &= ~f;
    hwgDrawableInvalidate(d);
}

#endif
