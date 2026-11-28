#include <string.h>
#include "a2dg.h"
#include "hgl.h"

typedef struct HWGImageCodec {
    void (*loadFile)(void *lib, HGError *err, void *bitmap, const char *path);
    void *(*streamCreate)(void *lib, void *bitmap);
    void (*streamDestroy)(void *s);
    int (*streamWrite)(void *s, const void *data, int n);
} HWGImageCodec;

typedef struct HWGRendererFunctions {
    void *unk00[11];
    void (*textureUpload)(void *r, void *t, int x, int y, int w, int h, const void *data);
    void *(*meshCreate)(void *r, HGLQuad *q, int n);
} HWGRendererFunctions;

typedef struct HWGPlatform {
    int unk00[3];
    void *loader;
} HWGPlatform;

typedef struct HWGContextImpl {
    int unk00[3];
    HWGPlatform *platform;
    int unk10[2];
    HWGRendererFunctions *renderer;
    int unk1c;
    void *pool;
} HWGContextImpl;

typedef struct HWGBitmapImpl {
    HWGDrawable base;
    int unk40[6];
    void *mesh;
    int unk5c[6];
    void *buffer;
    void *pixels;
    int format;
    void *image;
    void *stream;
} HWGBitmapImpl;

typedef struct HWGResource {
    unsigned short width;
    unsigned short height;
    int format;
    unsigned data[1];
} HWGResource;

extern void *hgSysMalloc(int size);
extern void hgSysFree(void *p);
extern int hgHasError(void *ctx) __asm__("FUN_0001ce54");
extern void *hwgContextRenderer(HWGContextImpl *c) __asm__("FUN_00015e3c");
extern void *hgPoolAlloc(void *pool, int format, int w, int h) __asm__("FUN_0001c030");
extern void *hgPoolTexture(void *e) __asm__("FUN_0001bf64");
extern void hgPoolOffset(void *e, int *x, int *y) __asm__("FUN_0001bfac");
extern void hgPoolFree(void *pool, void *e) __asm__("FUN_0001c13c");
extern HWGImageCodec *hwgLoaderCodec(void *l) __asm__("FUN_0001ab28");
extern void *hwgLoaderLib(void *l) __asm__("FUN_0001ab38");
extern void hwgDrawableInit(void *d, void *src) __asm__("FUN_00016664");
extern void hwgDrawableDone(void *d) __asm__("FUN_000166e8");
extern int hgResourceSize(int id, int *size) __asm__("FUN_00047804");
extern int hgResourceRead(int id, void *buf, int *got, int size) __asm__("FUN_00047768");

static __inline__ int hwgHasFlag(unsigned f, unsigned m)
{
    return (f & m) != 0;
}

static __inline__ int HWGBitmap_keep(HWGBitmapImpl *b)
{
    return hwgHasFlag(b->base.flags, 0x40);
}

static __inline__ int HWGBitmap_dirty(HWGBitmapImpl *b)
{
    return hwgHasFlag(b->base.flags, 8);
}

static __inline__ int hwgIsNull(void *p)
{
    return p == 0;
}

int HWGBitmap_createTexture(HWGBitmapImpl *b)
{
    HWGContextImpl *c = b->base.context;
    void *r = hwgContextRenderer(c);
    HGLQuad q;

    b->image = hgPoolAlloc(c->pool, b->format, b->base.width, b->base.height);
    if (b->image == 0)
        return 0;
    b->base.flags |= 8;
    q.x = 0.0f;
    q.y = 0.0f;
    q.w = b->base.width;
    q.h = b->base.height;
    q.texture = hgPoolTexture(b->image);
    hgPoolOffset(b->image, &q.sx, &q.sy);
    q.sw = b->base.width;
    q.sh = b->base.height;
    b->mesh = c->renderer->meshCreate(r, &q, 1);
    return !hwgIsNull(b->mesh);
}

int HWGBitmap_uploadTexture(HWGBitmapImpl *b)
{
    HWGContextImpl *c = b->base.context;
    void *r = hwgContextRenderer(c);
    int x, y;

    if (b->pixels != 0) {
        hgPoolOffset(b->image, &x, &y);
        c->renderer->textureUpload(r, hgPoolTexture(b->image), x, y, b->base.width, b->base.height, b->pixels);
        if (!HWGBitmap_keep(b)) {
            hgSysFree(b->buffer);
            b->pixels = 0;
            b->buffer = 0;
        }
    }
    return 1;
}

void HWGBitmap_destroy(HWGBitmapImpl *b);

HWGBitmapImpl *HWGBitmap_create(void **src)
{
    void *ctx = *src;
    HWGBitmapImpl *b = hgAllocChecked(ctx, sizeof(HWGBitmapImpl), 0, 0, 0);

    if (b == 0)
        return 0;
    if (!hgObjectCreate(b, 3, 5, (void (*)(void *))HWGBitmap_destroy, ctx)) {
        hgFree(ctx, b);
        return 0;
    }
    hwgDrawableInit(b, src);
    b->base.flags |= 2;
    b->buffer = 0;
    b->pixels = 0;
    b->image = 0;
    b->stream = 0;
    return b;
}

void HWGBitmap_destroy(HWGBitmapImpl *b)
{
    void *ctx = b->base.ctx;

    hwgDrawableDone(b);
    if (b->buffer != 0)
        hgSysFree(b->buffer);
    if (b->image != 0)
        hgPoolFree(b->base.context->pool, b->image);
    if (b->stream != 0)
        hwgLoaderCodec(b->base.context->platform->loader)->streamDestroy(b->stream);
    hgObjectDone(b);
    hgFree(ctx, b);
}

static __inline__ int HWGBitmap_bytesPerPixel(unsigned format)
{
    switch (format) {
    case 1:
    case 2:
        return 4;
    case 3:
        return 1;
    }
    return 0;
}

static __inline__ void hwgOr(HWGDrawable *d, int f)
{
    d->flags |= f;
}

static __inline__ void hwgSetFlag(HWGDrawable *d, int f, int on)
{
    if (on)
        d->flags |= f;
    else
        d->flags &= ~f;
}

int HWGBitmap_initEmpty(HWGBitmapImpl *b, unsigned format, int w, int h)
{
    void *ctx = b->base.ctx;
    int size;

    if (w <= 0 || h <= 0) {
        hgError(ctx, 2, "Invalid bitmap dimensions");
        return 0;
    }
    if (format - 1 > 2) {
        hgError(ctx, 2, "Invalid bitmap format");
        return 0;
    }
    b->base.width = w;
    b->base.height = h;
    b->format = format;
    size = w * h * HWGBitmap_bytesPerPixel(format);
    b->pixels = b->buffer = hgSysMalloc(size);
    b->stream = 0;
    hwgOr(&b->base, 0x40);
    if (b->buffer == 0) {
        hgOutOfMemory(ctx);
        return 0;
    }
    memset(b->pixels, 0xff, size);
    if (HWGBitmap_createTexture(b))
        return 1;
    hgOutOfMemory(ctx);
    return 0;
}

int HWGBitmap_initFromFile(HWGBitmapImpl *b, unsigned format, const char *path, int keep)
{
    void *ctx = b->base.ctx;
    void *l;
    void *lib;
    HGError err;

    if (format - 1 > 2) {
        hgError(ctx, 2, "Invalid bitmap format");
        return 0;
    }
    if (path == 0) {
        hgError(ctx, 1, "No file name");
        return 0;
    }
    b->format = format;
    b->stream = 0;
    hwgSetFlag(&b->base, 0x40, keep);
    l = b->base.context->platform->loader;
    lib = hwgLoaderLib(l);
    hgErrorInit(&err);
    hwgLoaderCodec(l)->loadFile(lib, &err, b, path);
    hgErrorReport(&err, ctx);
    if (hgHasError(ctx))
        return 0;
    b->pixels = b->buffer;
    if (!HWGBitmap_createTexture(b)) {
        hgOutOfMemory(ctx);
        return 0;
    }
    if (!keep)
        HWGBitmap_uploadTexture(b);
    return !hgHasError(ctx);
}

int HWGBitmap_initFromResource(HWGBitmapImpl *b, int high, int rid, int keep)
{
    void *ctx = b->base.ctx;
    int id = rid;
    int size = 0;
    HWGResource *res;
    int got;

    if (high != 0) {
        hgError(ctx, 6, "HWGBitmap_initFromResource: Resource ID must fit into 32 bits!");
        return 0;
    }
    b->format = 1;
    hwgSetFlag(&b->base, 0x40, keep);
    b->buffer = 0;
    b->pixels = 0;
    if (hgResourceSize(id, &size) != 0) {
        hgError(ctx, 2, "HWGBitmap_initFromResource: error getting resource!");
        return 0;
    }
    if (size <= 8) {
        hgError(ctx, 6, "HWGBitmap_initFromResource: invalid resource size");
        return 0;
    }
    res = hgSysMalloc(size + 4);
    if (res == 0) {
        hgOutOfMemory(ctx);
        return 0;
    }
    b->buffer = res;
    *(unsigned *)((char *)res + size) = 0xcafebabe;
    got = 0;
    if (hgResourceRead(id, b->buffer, &got, size) != 0) {
        hgError(ctx, 6, "HWGBitmap_initFromResource: error getting resource data");
        return 0;
    }
    if (got != size) {
        hgError(ctx, 6, "HWGBitmap_initFromResource: Bad length of resource data retrieved");
        return 0;
    }
    if (res->format == 0) {
        unsigned *p = res->data;
        int n;

        for (n = res->width * res->height; n > 0; n--) {
            unsigned v = *p;

            *p++ = (v >> 24) | (((v >> 16) & 0xff) << 8) | (((v >> 8) & 0xff) << 16) | (v << 24);
        }
    } else if (res->format != 1) {
        hgError(ctx, 6, "HWGBitmap_initFromResource: unsupported Bitmap format!");
        return 0;
    }
    if (*(unsigned *)((char *)b->buffer + size) != 0xcafebabe) {
        hgError(ctx, 6, "HWGBitmap_initFromResource: memory guard overwritten!");
        return 0;
    }
    b->base.width = res->width;
    b->base.height = res->height;
    b->pixels = res->data;
    if (!HWGBitmap_createTexture(b)) {
        hgOutOfMemory(ctx);
        return 0;
    }
    if (!HWGBitmap_keep(b) && !HWGBitmap_uploadTexture(b)) {
        hgOutOfMemory(ctx);
        return 0;
    }
    return 1;
}

int HWGBitmap_initStream(HWGBitmapImpl *b, unsigned format, int keep)
{
    void *ctx = b->base.ctx;
    void *l;
    void *lib;

    if (format - 1 > 2) {
        hgError(ctx, 2, "Invalid bitmap format");
        return 0;
    }
    b->format = format;
    hwgSetFlag(&b->base, 0x40, keep);
    l = b->base.context->platform->loader;
    lib = hwgLoaderLib(l);
    b->stream = hwgLoaderCodec(l)->streamCreate(lib, b);
    return b->stream != 0;
}

int HWGBitmap_processImageStream(HWGBitmapImpl *b, HGJArray *a, int n)
{
    void *l = b->base.context->platform->loader;
    int r;
    void *data = 0;
    void *ctx = b->base.ctx;
    HWGImageCodec *codec = hwgLoaderCodec(l);

    if (n == 0)
        return 1;
    if (n > 0) {
        data = hgjArrayBytes(a, 0, n);
        if (data == 0) {
            hgError(ctx, 6, "Can't read stream from java");
            return 0;
        }
    }
    r = codec->streamWrite(b->stream, data, n);
    if (n > 0)
        hgjArrayRelease(a);
    switch (r) {
    case 3:
        codec->streamDestroy(b->stream);
        b->stream = 0;
        if (!HWGBitmap_createTexture(b))
            hgOutOfMemory(ctx);
        else if (!HWGBitmap_keep(b))
            HWGBitmap_uploadTexture(b);
    case 0:
    case 1:
        return 0;
    case 2:
        return 1;
    }
    return 0;
}

int HWGBitmap_update(HWGBitmapImpl *b)
{
    if (b->image == 0 && !HWGBitmap_createTexture(b)) {
        hgOutOfMemory(b->base.ctx);
        return 0;
    }
    if (!HWGBitmap_dirty(b))
        return 0;
    if (!HWGBitmap_uploadTexture(b)) {
        hgError(b->base.ctx, 6, "Could not update texture data");
        return 0;
    }
    hwgSetFlag(&b->base, 8, 0);
    return 1;
}

int HWGBitmap_setTextureBuffer(HWGBitmapImpl *b, HGJArray *a)
{
    void *ctx = b->base.ctx;
    int len = hgjArrayLength(a);
    int n = b->base.width * b->base.height;
    int *p;

    if (a == 0) {
        hgError(ctx, 1, "null pixel array");
        return 0;
    }
    if (len < n) {
        hgError(ctx, 5, "pixel array too small");
        return 0;
    }
    if (b->pixels == 0)
        return 0;
    p = hgjArrayIntsRW2(a, 0, n);
    memcpy(b->pixels, p, n * 4);
    hgjArrayRelease(a);
    b->base.flags |= 8;
    return 1;
}

int HWGBitmap_getTextureBuffer(HWGBitmapImpl *b, HGJArray *a)
{
    void *ctx = b->base.ctx;
    int len = hgjArrayLength(a);
    int n = b->base.width * b->base.height;
    int *p;

    if (a == 0) {
        hgError(ctx, 1, "null pixel array");
        return 0;
    }
    if (len < n) {
        hgError(ctx, 5, "pixel array too small");
        return 0;
    }
    if (b->pixels == 0)
        return 0;
    p = hgjArrayIntsRW2(a, 0, n);
    memcpy(p, b->pixels, n * 4);
    hgjArrayRelease(a);
    return 1;
}
