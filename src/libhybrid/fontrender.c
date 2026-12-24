#include <string.h>

typedef struct T2K {
    char pad000[100];
    int horizontalValid;
    char pad068[160 - 104];
    int verticalValid;
    char pad0a4[208 - 164];
    int advanceX;
    int advanceY;
    char pad0d8[224 - 216];
    int top;
    int left;
    char pad0e8[236 - 232];
    int verticalAdvanceX;
    int verticalAdvanceY;
    char pad0f4[252 - 244];
    int verticalTop;
    int verticalLeft;
    char pad104[268 - 260];
    int width;
    int height;
    int rowBytes;
    char *image;
    char pad11c[376 - 284];
    int embeddedBitmaps;
} T2K;

typedef struct HGFontContext {
    void *env;
} HGFontContext;

typedef struct HGFontFace {
    HGFontContext *context;
    char pad004[1068 - 4];
    T2K *scaler;
    char pad430[1080 - 1072];
    char *buffer;
    int bufferSize;
    int rendered;
} HGFontFace;

typedef struct HGGlyphInfo {
    short width;
    short height;
    float advanceX;
    float advanceY;
    short left;
    short top;
} HGGlyphInfo;

extern void T2K_RenderGlyph(T2K *t, short ch, int fx, int fy, int greyLevel, int cmd, int *err);
extern int T2K_GetGlyphIndex(T2K *t, unsigned short ch, int *err);
extern int T2K_GlyphSbitsExists(T2K *t, int glyph, int *err);
extern int hgHasError(void *env);
extern void hgFree(void *env, void *p);
extern void *hgAllocChecked(void *env, int size, int a, int b, int c);

int hgFontRender(HGFontFace *face, short ch, char **bitmap, HGGlyphInfo *g)
{
    int err = 0;
    T2K *t = face->scaler;

    T2K_RenderGlyph(t, ch, 0, 0, 3, 0x82, &err);
    if (err != 0 || hgHasError(face->context->env))
        return 0;
    face->rendered = 1;
    if (g != 0) {
        if (t->horizontalValid) {
            g->left = t->left >> 6;
            g->top = t->top >> 6;
            g->advanceX = t->advanceX >> 16;
            g->advanceY = t->advanceY >> 16;
        } else if (t->verticalValid) {
            g->left = t->verticalLeft >> 6;
            g->top = t->verticalTop >> 6;
            g->advanceX = t->verticalAdvanceX >> 16;
            g->advanceY = t->verticalAdvanceY >> 16;
        } else {
            return 0;
        }
        if (t->image != 0) {
            g->width = t->width;
            g->height = t->height;
        } else {
            g->width = 0;
            g->height = 0;
        }
    }
    if (t->embeddedBitmaps) {
        char *p = t->image;

        if (p != 0) {
            int status;
            int glyph = T2K_GetGlyphIndex(t, ch, &status);

            if (T2K_GlyphSbitsExists(t, glyph, &status)) {
                int x;
                int y;

                for (y = 0; y < t->height; y++)
                    for (x = 0; x < t->width; x++) {
                        *p <<= 1;
                        p++;
                    }
            }
        }
    }
    if (bitmap != 0) {
        char *src = t->image;

        if (src == 0) {
            *bitmap = 0;
        } else if (t->rowBytes == t->width) {
            *bitmap = src;
        } else {
            int size = t->width * t->height;
            char *dst;
            int y;

            if (face->bufferSize < size) {
                if (face->buffer != 0)
                    hgFree(face->context->env, face->buffer);
                face->buffer = hgAllocChecked(face->context->env, size, 0, 0, 0);
                if (face->buffer == 0)
                    return 0;
                face->bufferSize = size;
            }
            dst = face->buffer;
            for (y = 0; y < t->height; y++) {
                memcpy(dst, src, t->width);
                dst += t->width;
                src += t->rowBytes;
            }
            *bitmap = face->buffer;
        }
    }
    return 1;
}
