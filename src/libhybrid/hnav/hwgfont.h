#ifndef HWGFONT_H
#define HWGFONT_H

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

struct HWGGlyph;

extern void *hgFontOpen(void *impl, const jchar *name, int n, int style);
extern const jchar *hgFontFamilyName(void *face, int *len);
extern int hgFontStyle(void *face);
extern void hgFontSetSize(void *face, int size);
extern void hgFontGetMetrics(void *face, int *m);
extern void hgFontGetMaxGlyph(void *face, int *w, int *h);
extern int hgFontKerning(void *face, short a, short b, float *kx, float *ky);
extern int hgFontRender(void *face, short ch, void **bitmap, struct HWGGlyph *g);
extern void hgFontFreeBitmap(void *face);

#define hwgFontFamilyName(f, len) hgFontFamilyName((f)->face, len)
#define hwgFontStyleOf(f) hgFontStyle((f)->face)
#define hwgFontSetSize(f) hgFontSetSize((f)->face, (f)->size)
#define hwgFontKerning(f, a, b, kx, ky) hgFontKerning((f)->face, a, b, kx, ky)
#define hwgFontRender(f, ch, bitmap, g) hgFontRender((f)->face, ch, bitmap, g)
#define hwgFontFreeBitmap(f) hgFontFreeBitmap((f)->face)

#endif
