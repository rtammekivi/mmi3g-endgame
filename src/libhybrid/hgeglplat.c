#include <stdlib.h>
#include "hgegli.h"

typedef struct VGIBlock {
    void *data;
    unsigned size;
} VGIBlock;

typedef struct HGEGLPixmap {
    int unk00[2];
    int stride;
    int unk0c[3];
    int buffer;
    unsigned char unk1c[4];
} HGEGLPixmap;

typedef struct HGEGLConfigRow {
    unsigned char r, g, b, a, d;
    unsigned char unk05[3];
    int id;
} HGEGLConfigRow;

extern const HGEGLConfigRow hgeglConfigRows[10] __asm__("d_00048cac") __attribute__((visibility("hidden")));

void hgeglConfigPatch(int *a, HGEGLState *s) __asm__("FUN_000250d0");

void hgeglNop(void)
{
}

void *vgiAllocTagged(unsigned tag, int size)
{
    return malloc(size);
}

void vgiFreeTagged(unsigned tag, void *p)
{
    if (p != 0)
        free(p);
}

void *vgiReallocTagged(unsigned tag, void *p, unsigned size)
{
    return realloc(p, size);
}

void *vgiRawMalloc(unsigned size)
{
    return malloc(size);
}

void vgiRawFree(void *p, unsigned size)
{
    free(p);
}

VGIBlock *vgiRawBlockCreate(unsigned tag, unsigned size)
{
    VGIBlock *b = vgiAllocTagged(hgeglTag(), 8);
    void *d;
    if (b == 0)
        return 0;
    b->size = size;
    d = vgiRawMalloc(size);
    if (d == 0) {
        vgiFreeTagged(hgeglTag(), b);
        return 0;
    }
    b->data = d;
    return b;
}

void vgiFreeTagged2(unsigned tag, void *p)
{
    VGIBlock *b = p;
    if (b != 0) {
        vgiRawFree(b->data, b->size);
        vgiFreeTagged(hgeglTag(), b);
    }
}

int vgiRawLoadWord(int *p)
{
    return *p;
}

int vgiApiTryLock(int a, int b)
{
    return 1;
}

void vgiApiUnlock(int a, int b)
{
}

int vgiMutexInit(void *m)
{
    *(unsigned *)m = 0xfeaffdaf;
    return 1;
}

void vgiMutexDestroy(void *m)
{
    *(unsigned *)m = 0;
}

void vgiMutexLock(void *m)
{
}

void vgiMutexUnlock(void *m)
{
}

int vgiThreadEqual(int a, int b)
{
    return a == b;
}

int vgiThreadSelf(void)
{
    return 1;
}

int hgeglPixmapMatches(EGLConfig config, void *pixmap)
{
    int a[29];
    const unsigned char *p = pixmap;
    hgeglConfigGet(a, config, 0);
    if (p[12] == a[4] && p[13] == a[3] && p[14] == a[2] && p[15] == a[1] && p[16] == a[24])
        return 1;
    return 0;
}

int hgeglValidWindow(void *window)
{
    return 0;
}

int hgeglValidPixmap(void *pixmap)
{
    HGEGLPixmap *p = pixmap;
    int r = 0;
    if (p != 0 && p->buffer != 0)
        r = 1;
    return r;
}

void hgeglWindowSize(HGEGLSurface *sf, int *w, int *h)
{
}

void hgeglPixmapSize(const int *pixmap, int *w, int *h)
{
    *w = pixmap[0];
    *h = pixmap[1];
}

void hgeglSurfaceResolve(HGEGLSurface *sf)
{
}

void hgeglWindowRelease(HGEGLSurface *sf)
{
}

void hgeglPixmapRelease(HGEGLSurface *sf)
{
}

int hgeglPixmapAttach(HGEGLSurface *sf, int on)
{
    if (sf->type == 2) {
        HGEGLPixmap *p = sf->u4c.pixmap;
        sf->buffer = (void *)p->buffer;
        sf->stride = p->stride;
    }
    return 1;
}

void hgeglConfigPatch(int *a, HGEGLState *s)
{
    int i;
    for (i = 0; i <= 9; i++) {
        const HGEGLConfigRow *r = &hgeglConfigRows[i];
        if (r->r == a[4] && r->g == a[3] && r->b == a[2] && r->a == a[1] && r->d == a[24]) {
            a[15] = r->id;
            break;
        }
    }
}

void hgeglPixmapChannels(int *a, HGEGLSurface *sf, HGEGLState *s)
{
    if (sf->type == 2) {
        const unsigned char *p = sf->u4c.pixmap;
        a[7] = p[17];
        a[8] = p[18];
        a[9] = p[19];
        a[10] = p[20];
    }
}

int hgeglDisplayOpen(HGEGLDisplay *d)
{
    return 1;
}

void hgeglSurfaceNop(void)
{
}

int hgeglValidNative(void *native)
{
    return native == 0;
}

void hgeglStateInit(HGEGLState *s)
{
    s->missing = 5;
}

extern void vgiBackendInit(void *b);

void *hgeglBackendInit(int api, HGEGLState *s)
{
    void *r = 0;
    if (api == 1)
        r = (void *)vgiBackendInit;
    else if (api == 0)
        r = 0;
    else
        r = (api != 2) ? r : 0;
    return r;
}

void vgiSetError(VGIContext *ctx, int error)
{
    if (ctx->unk34c == 0)
        ctx->unk34c = error;
}

int vgiIsAligned(const void *p, int align)
{
    return ((int)p & (align - 1)) == 0;
}

typedef union VGIFloat {
    int i;
    float f;
} VGIFloat;

static __inline__ int vgiBits(float f)
{
    VGIFloat u;
    u.f = f;
    return u.i;
}

extern int vgiFloatClean(int bits) __asm__("hgFloatClean");

int vgiParamGeti(float *a, int fl, int count, int i)
{
    if ((a == 0) | (i >= count))
        return 0;
    if (fl) {
        return vgiFtoi(vgiFloatClean(vgiBits(a[i])));
    }
    return ((int *)a)[i];
}

void vgiParamSeti(float *a, int fl, int count, int i, int v)
{
    if (i >= count)
        return;
    if (fl)
        a[i] = v;
    else
        ((int *)a)[i] = v;
}

void vgiParamSetu(float *a, int fl, int count, int i, unsigned v)
{
    if (i >= count)
        return;
    if (fl)
        a[i] = v;
    else
        ((unsigned *)a)[i] = v;
}

float vgiParamGetf(float *a, int fl, int count, int i)
{
    if ((a == 0) | (i >= count))
        return 0.0f;
    if (fl) {
        VGIFloat r;
        float f;
        r.i = vgiFloatClean(vgiBits(a[i]));
        f = r.f;
        return f;
    }
    return ((int *)a)[i];
}

void vgiParamSetf(float *a, int fl, int count, int i, float v)
{
    if (i >= count)
        return;
    if (fl) {
        a[i] = v;
    } else {
        int *p = (int *)((i << 2) + (int)a);
        *p = vgiFtoi(vgiBits(v));
    }
}
