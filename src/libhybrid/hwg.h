#ifndef HWG_H
#define HWG_H

#include "a2dg.h"
#include "hgl.h"

typedef struct HWGRendererFunctions {
    void *(*create)(void *ctx, void *gl);
    void (*destroy)(void *r);
    void (*setViewport)(void *r, int w, int h);
    void (*setScissor)(void *r, int x, int y, int w, int h);
    void (*setColor)(void *r, unsigned argb);
    void (*setTransform)(void *r, float tx, float ty, float sx, float sy, float angle, float cx, float cy);
    void (*clear)(void *r, unsigned argb);
    void (*readPixels)(void *r, void *buf, int w, int h);
    void (*setStencilTest)(void *r, int enable);
    void *(*textureCreate)(void *r, int w, int h, int format);
    void (*textureDestroy)(void *r, void *t);
    void (*textureUpload)(void *r, void *t, int x, int y, int w, int h, const void *data);
    void *(*meshCreate)(void *r, HGLQuad *q, int n);
    int (*meshSetColors)(void *r, void *m, const void *colors);
    void (*meshDestroy)(void *r, void *m);
    void (*drawMesh)(void *r, void *m, int colored, int smooth);
    void (*getMaxTextureSize)(void *r, int *w, int *h);
    void (*beginCopy)(void *r, void *t, int x, int y, int w, int h, float scale);
    void (*endCopy)(void *r, void *t);
    void (*beginStencil)(void *r);
    void (*resetStencil)(void *r);
    int (*getTextureMemory)(void *r);
    int (*hasError)(void *r);
} HWGRendererFunctions;

typedef struct HWGImageCodec {
    void (*loadFile)(void *lib, HGError *err, void *bitmap, const char *path);
    void *(*streamCreate)(void *lib, void *bitmap);
    void (*streamDestroy)(void *s);
    int (*streamWrite)(void *s, const void *data, int n);
} HWGImageCodec;

typedef struct HWGPlatform HWGPlatform;

typedef struct HWGDisplay {
    void *ctx;
    int unk04;
    int refs;
    HWGPlatform *platform;
    void *hgf;
} HWGDisplay;

typedef struct HWGContextImpl {
    void *ctx;
    int unk04;
    int refs;
    HWGDisplay *display;
    void *gl;
    unsigned clearColor;
    HWGRendererFunctions *funcs;
    void *renderer;
    void *pool;
    int width;
    int height;
    HWGDrawable *last;
} HWGContextImpl;

typedef struct HWGRenderState {
    int x;
    int y;
    int w;
    int h;
    float tx;
    float ty;
    float opacity;
    void *mask;
} HWGRenderState;

extern void *hgSysMalloc(int size);
extern void hgSysFree(void *p);
extern int hgHasError(void *ctx) __asm__("FUN_0001ce54");

extern void *hwgPlatformImpl(HWGPlatform *p) __asm__("FUN_0001a6f0");
extern void *hwgPlatformGL(HWGPlatform *p) __asm__("FUN_0001a6fe");
extern HWGContextImpl *hwgPlatformCurrent(HWGPlatform *p) __asm__("FUN_0001a70c");
extern HWGImageCodec *hwgPlatformCodec(HWGPlatform *p) __asm__("FUN_0001ab28");
extern void *hwgPlatformImageLib(HWGPlatform *p) __asm__("FUN_0001ab38");
extern int hwgSurfaceWidth(void *s) __asm__("FUN_0001ac84");
extern int hwgSurfaceHeight(void *s) __asm__("FUN_0001acb4");

extern void hwgDrawableInit(void *d, void *src) __asm__("FUN_00016664");
extern void hwgDrawableDone(void *d) __asm__("FUN_000166e8");
extern void hwgDrawableCommit(HWGDrawable *d) __asm__("FUN_00016ad0");
extern int hwgDrawableValidate(HWGDrawable *d) __asm__("FUN_00017bfc");
extern void hwgDrawableRender(HWGDrawable *d, HWGRenderState *s) __asm__("FUN_00017dc4");

void *HWGContextImpl_getRenderer(HWGContextImpl *c);
int HWGContextImpl_checkIsCurrent(HWGContextImpl *c);

static __inline__ int hwgHasFlag(unsigned f, unsigned m)
{
    return (f & m) != 0;
}

static __inline__ void hwgSetFlag(HWGDrawable *d, int f, int on)
{
    if (on)
        d->flags |= f;
    else
        d->flags &= ~f;
}

#endif
