#include "hg.h"

typedef struct HWGPathNode {
    char *path;
    struct HWGPathNode *next;
} HWGPathNode;

typedef struct HWGPathList {
    HWGPathNode *head;
    HWGPathNode *tail;
    void *ctx;
} HWGPathList;

typedef struct HGFontManager {
    void *ctx;
    struct HGFontFace *faces;
    int unk08;
    int resolution;
} HGFontManager;

typedef struct HGFontFace {
    HGFontManager *manager;
    const unsigned short *name;
    int nameLength;
    int style;
    int size;
    char pad[1068 - 20];
    int *scaler;
    char pad2[20];
    struct HGFontFace *next;
} HGFontFace;

extern void hgFontManagerInit(HGFontManager *m, HWGPathList *paths) __asm__("FUN_00006c0c");
extern void hgFontFaceDestroy(HGFontFace *f);
extern int hgCharsEqual(const unsigned short *a, int n, const unsigned short *b, int m);
extern int T2K_NewTransformation(void *t, int a, int xr, int yr, int *trans, int b, int *err);

static __inline__ int hgRoundOut(int v)
{
    int i = (short)(v >> 16);

    if ((unsigned short)v != 0) {
        if (i < 0)
            i--;
        else
            i++;
    }
    return i;
}

static __inline__ unsigned short hgRoundOutW(int v)
{
    int i = (short)(v >> 16);

    if ((unsigned short)v != 0) {
        if (i < 0)
            i--;
        else
            i++;
    }
    return i;
}

static __inline__ unsigned short hgRoundOutR3(int v)
{
    register int i __asm__("r3") = (short)(v >> 16);

    if ((unsigned short)v != 0) {
        if (i < 0)
            i--;
        else
            i++;
    }
    return i;
}

HGFontManager *hgFontManagerCreate(void *ctx, int n, HWGPathList *paths)
{
    HGFontManager *m = hgAlloc(ctx, 16, 0, 0, 0);

    if (m == 0)
        return 0;
    m->ctx = ctx;
    m->resolution = n;
    hgFontManagerInit(m, paths);
    if (m->unk08 == 0) {
        hgFree(ctx, m);
        return 0;
    }
    return m;
}

void hgFontManagerDestroy(HGFontManager *m)
{
    HGFontFace *f = m->faces;

    while (f != 0) {
        HGFontFace *c = f;

        f = f->next;
        hgFontFaceDestroy(c);
        hgFree(m->ctx, c);
    }
    hgFree(m->ctx, m);
}

HGFontFace *hgFontOpen(HGFontManager *m, const unsigned short *name, int n, int style)
{
    HGFontFace *f = m->faces;

    while (f != 0) {
        if (hgCharsEqual(f->name, f->nameLength, name, n) && f->style == style)
            return f;
        f = f->next;
    }
    return 0;
}

const unsigned short *hgFontFamilyName(HGFontFace *f, int *len)
{
    *len = f->nameLength;
    return f->name;
}

int hgFontStyle(HGFontFace *f)
{
    return f->style;
}

void hgFontSetSize(HGFontFace *f, int size)
{
    if (f->size != size) {
        int err = 0;
        int m[4];

        m[0] = size << 16;
        m[1] = 0;
        m[2] = 0;
        m[3] = size << 16;
        T2K_NewTransformation(f->scaler, 1, f->manager->resolution, f->manager->resolution, m, 1, &err);
        f->size = size;
    }
}

void hgFontGetMetrics(HGFontFace *f, int *m)
{
    int *s = f->scaler;

    m[0] = hgRoundOut(s[27]);
    m[1] = hgRoundOut(s[29]);
    m[2] = s[74];
    m[3] = s[74] - hgRoundOut(s[29] - s[27]);
    m[4] = hgRoundOut(s[27]);
    m[5] = hgRoundOut(s[29]);
    m[6] = hgRoundOut(s[32]);
}

void hgFontGetMaxGlyph(HGFontFace *f, int *w, int *h)
{
    int *s = f->scaler;
    register int *b __asm__("r1");
    unsigned ww;
    register unsigned hh __asm__("r2");

    if (s[25] != 0) {
        ww = hgRoundOutW(s[32]);
        b = s + 16;
    } else {
        ww = hgRoundOutW(s[47]);
        b = s + 31;
    }
    hh = hgRoundOutR3(b[11] - b[13]);
    *w = ww;
    *h = hh;
}
