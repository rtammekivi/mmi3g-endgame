#include "hwg.h"
#include "hwgfont.h"

extern void *hgFontManagerCreate(void *ctx, int n, void *paths);
extern void hgFontManagerDestroy(void *m);
extern const jchar *hgFontFamilyName(void *face, int *len);
extern int hgFontStyle(void *face);
extern void *hgFontOpen(void *m, const jchar *name, int n, int style, int size);
extern void hgFontSetSize(void *face, int size);
extern void hgFontGetMetrics(void *face, int *m);
extern void hgFontGetMaxGlyph(void *face, int *w, int *h);
extern int hgFontKerning(void *face, short a, short b, float *kx, float *ky);
extern int hgFontRender(void *face, short ch, void **bitmap, struct HWGGlyph *g);
extern void hgFontFreeBitmap(void *face);

static HWGFontFunctions hgFontFunctions = {
    hgFontManagerCreate,
    hgFontManagerDestroy,
    hgFontFamilyName,
    hgFontStyle,
    hgFontOpen,
    hgFontSetSize,
    hgFontGetMetrics,
    hgFontGetMaxGlyph,
    hgFontKerning,
    hgFontRender,
    hgFontFreeBitmap,
};

HWGFontFunctions *hgFontGetFunctions(void)
{
    return &hgFontFunctions;
}
