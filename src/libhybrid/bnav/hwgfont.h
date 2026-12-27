#ifndef HWGFONT_H
#define HWGFONT_H

struct HWGGlyph;

typedef struct HWGFontFunctions {
    void *(*managerCreate)(void *ctx, int n, void *paths);
    void (*managerDestroy)(void *m);
    const jchar *(*familyName)(void *face, int *len);
    int (*style)(void *face);
    void *(*open)(void *m, const jchar *name, int n, int style, int size);
    void (*setSize)(void *face, int size);
    void (*getMetrics)(void *face, int *m);
    void (*getMaxGlyph)(void *face, int *w, int *h);
    int (*kerning)(void *face, short a, short b, float *kx, float *ky);
    int (*render)(void *face, short ch, void **bitmap, struct HWGGlyph *g);
    void (*freeBitmap)(void *face);
} HWGFontFunctions;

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
    HWGFontFunctions *funcs;
} HWGFont;

extern HWGFontFunctions *hgFontGetFunctions(void);
extern HWGFontFunctions *hgBitmapFontGetFunctions(void);

extern void *hwgPlatformFonts(struct HWGPlatform *p);
extern void *HWGContextImpl_getPlatformFonts(HWGContextImpl *c);

#define hwgFontFamilyName(f, len) (f)->funcs->familyName((f)->face, len)
#define hwgFontStyleOf(f) (f)->funcs->style((f)->face)
#define hwgFontSetSize(f) (f)->funcs->setSize((f)->face, (f)->size)
#define hwgFontKerning(f, a, b, kx, ky) (f)->funcs->kerning((f)->face, a, b, kx, ky)
#define hwgFontRender(f, ch, bitmap, g) (f)->funcs->render((f)->face, ch, bitmap, g)
#define hwgFontFreeBitmap(f) (f)->funcs->freeBitmap((f)->face)

#endif
