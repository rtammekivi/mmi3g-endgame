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
    int flags;
} HWGRenderState;

extern void *hgSysMalloc(int size);
extern void hgSysFree(void *p);
extern int hgHasError(void *ctx);

extern void *hwgPlatformImpl(HWGPlatform *p);
extern void *hwgPlatformGL(HWGPlatform *p);
extern HWGContextImpl *hwgPlatformCurrent(HWGPlatform *p);
extern HWGImageCodec *hwgPlatformCodec(HWGPlatform *p);
extern void *hwgPlatformImageLib(HWGPlatform *p);

typedef struct HWGFontPages {
    int n;
    void **slots;
} HWGFontPages;

typedef struct HWGFont {
    void *ctx;
    int unk04;
    int refs;
    HWGContextImpl *context;
    void *face;
    int size;
    int ascent;
    int descent;
    int height;
    int leading;
    int maxAscent;
    int maxDescent;
    int maxAdvance;
    struct HWGGlyphCache *cache;
    int maxW;
    int maxH;
    HWGFontPages pages;
} HWGFont;

typedef struct HWGGlyph {
    short w;
    short h;
    float advance;
    float advanceY;
    short left;
    short top;
} HWGGlyph;

typedef struct HWGGlyphEntry {
    int page;
    int x;
    int y;
    short ch;
    unsigned index;
    int refs;
    struct HWGGlyphEntry *next;
    struct HWGGlyphEntry *prev;
    HWGGlyph glyph;
} HWGGlyphEntry;

typedef struct HWGHashAlloc {
    void *ctx;
    void *(*alloc)(void *ctx, int size, const char *what);
    void (*free)(void *ctx, void *p);
} HWGHashAlloc;

typedef struct HWGHash {
    unsigned (*hash)(int key);
    int (*equals)(int a, int b);
    int capacity;
    int count;
    int used;
    void *block;
    int *keys;
    void **values;
    unsigned *hashes;
    int error;
    HWGHashAlloc alloc;
} HWGHash;

typedef struct HWGGlyphCache {
    HWGFont *font;
    void *ctx;
    unsigned used;
    int w;
    int h;
    int perPage;
    int cols;
    int rows;
    HWGGlyphEntry *lru;
    HWGHash *hash;
} HWGGlyphCache;

extern void hgFontSetSize(void *face, int size) __asm__("FUN_00006f50");
typedef struct HWGTextureManager HWGTextureManager;
typedef struct HWGTextureEntry HWGTextureEntry;

HWGTextureManager *hgPoolCreate(HWGContextImpl *c);
void hgPoolDestroy(HWGTextureManager *m);
void hgPoolPrintStats(HWGTextureManager *m);
int hgPoolInit(HWGTextureManager *m, int format, int w, int h, int size, int maxPage);
void *hgPoolAlloc(HWGTextureManager *m, int format, int w, int h);
void hgPoolFree(HWGTextureManager *m, HWGTextureEntry *e);
void *hgPoolTexture(HWGTextureEntry *e);
void hgPoolOffset(HWGTextureEntry *e, int *x, int *y);

void *HWGContextImpl_getPlatformImpl(HWGContextImpl *c);
void *HWGFont_getPage(HWGFont *f, unsigned i);
HWGGlyphCache *hwgGlyphCacheCreate(HWGFont *f, int w, int h);
void hwgGlyphCacheDestroy(HWGGlyphCache *c);
void hwgGlyphCacheAdd(HWGGlyphCache *c, short ch);
void hwgGlyphCacheRelease(HWGGlyphCache *c, short ch);
void hwgGlyphCacheGet(HWGGlyphCache *c, short ch, HWGGlyphEntry **e);
unsigned hwgHashInt(int key);
int hwgHashIntEquals(int a, int b);
int hwgHashInit(HWGHash *h, unsigned (*hash)(int), int (*equals)(int, int), HWGHashAlloc *a);
void hwgHashDone(HWGHash *h);
void *hwgHashGet(HWGHash *h, int key);
int hwgHashPut(HWGHash *h, int key, void *value);
int hwgHashRemove(HWGHash *h, int key, int *k, void **v);
int hwgHashNext(HWGHash *h, int i);

void HWGDrawable_init(HWGDrawable *d, HWGContextImpl *c);
void HWGDrawable_done(HWGDrawable *d);
void HWGDrawable_commit(HWGDrawable *d);
int HWGDrawable_validate(HWGDrawable *d);
void HWGDrawable_render(HWGDrawable *d, HWGRenderState *s);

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
