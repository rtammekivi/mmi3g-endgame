#include <stdio.h>
#include <string.h>
#include "hwg.h"
#include "hwgdisplay.h"
#include "hwgfont.h"

typedef struct HGBitmapStream {
    char *data;
    int pos;
    int size;
} HGBitmapStream;

typedef struct HGBitmapGlyph {
    unsigned short code;
    short x;
    short y;
    short width;
    short height;
    short left;
    short advance;
} HGBitmapGlyph;

typedef struct HGKernPair {
    unsigned short key[2];
    float x;
    float y;
} HGKernPair;

typedef struct HGKernPairX {
    unsigned short key[2];
    float x;
} HGKernPairX;

typedef struct HGBitmapFontManager {
    void *ctx;
    struct HGBitmapFont *fonts;
    int count;
    int resolution;
} HGBitmapFontManager;

typedef struct HGBitmapFont {
    HGBitmapFontManager *manager;
    unsigned short *name;
    int nameLength;
    int style;
    void *unk10;
    unsigned maxWidth;
    unsigned maxHeight;
    char *bitmap;
    struct HGBitmapFont *file;
    char *pixels;
    int scanned;
    int fontOffset;
    int paramOffset;
    int metricsOffset;
    int glyphOffset;
    int layoutOffset;
    int dataOffset;
    int data4Offset;
    int kernOffset;
    int kernXOffset;
    int glyphCount;
    int kernCount;
    int top;
    struct {
        int size;
        int unk04;
        char name[128];
    } params;
    int metrics[7];
    struct {
        int width;
        int height;
        int firstColumn;
        int baseline;
        int startRow;
        int endRow;
        int leftRow;
        int rightRow;
        int topColumn;
    } layout;
    struct {
        int x;
        int y;
        int unk08;
    } kerning;
    HGKernPair *kerns;
    HGKernPairX *kernsX;
    HGBitmapGlyph *glyphs;
    HGBitmapStream stream;
    struct HGBitmapFont *next;
} HGBitmapFont;

typedef struct HGListEntry {
    char name[260];
    struct HGListEntry *next;
} HGListEntry;

typedef struct HGList {
    HGListEntry *head;
    int unk04;
    void *ctx;
} HGList;

extern void *gzopen(const char *path, const char *mode);
extern int gzread(void *gz, void *buf, unsigned len);
extern int gzclose(void *gz);
extern HGList *hgListCreate(void *ctx);
extern void hgListDestroy(HGList *l);
extern void hgListScan(HGList *l, const char *path, int mode, const char *suffix);
extern char *hgPathNormalize(const char *path, void *ctx);
extern int hgCharsEqual(const unsigned short *a, int n, const unsigned short *b, int m);

static int hgBitmapRead(void *buf, int size, int n, HGBitmapFont *f)
{
    int len = size * n;

    if (f->stream.pos + len > f->stream.size)
        len = f->stream.size - f->stream.pos;
    memcpy(buf, f->stream.data + f->stream.pos, len);
    f->stream.pos += len;
    return len;
}

static int hgBitmapSeek(HGBitmapFont *f, int off, int whence)
{
    if (whence == 1)
        off += f->stream.pos;
    else if (whence == 2)
        off += f->stream.size;
    f->stream.pos = off;
    return f->stream.size > off;
}

static int hgBitmapMore(HGBitmapFont *f)
{
    return f->stream.pos < f->stream.size;
}

static int hgBitmapClose(HGBitmapFont *f)
{
    if (f->stream.data != 0) {
        hgFree(f->manager->ctx, f->stream.data);
        f->stream.data = 0;
        return 1;
    }
    return 0;
}

static int hgBitmapError(HGBitmapFont *f)
{
    return 0;
}

static int hgBitmapGlyphCount(HGBitmapFont *f)
{
    return f->glyphCount;
}

static int hgBitmapCountSize(HGBitmapFont *f)
{
    return 4;
}

static int hgBitmapGlyphX(HGBitmapFont *f, int i)
{
    return f->glyphs[i].x;
}

static int hgBitmapGlyphY(HGBitmapFont *f, int i)
{
    return f->glyphs[i].y;
}

static int hgBitmapGlyphWidth(HGBitmapFont *f, int i)
{
    return f->glyphs[i].width;
}

static int hgBitmapGlyphHeight(HGBitmapFont *f, int i)
{
    return f->glyphs[i].height;
}

static int hgBitmapGlyphLeft(HGBitmapFont *f, int i)
{
    return f->glyphs[i].left;
}

static int hgBitmapGlyphAdvance(HGBitmapFont *f, int i)
{
    return f->glyphs[i].advance;
}

static unsigned short hgBitmapGlyphCode(HGBitmapFont *f, int i)
{
    return f->glyphs[i].code;
}

static int hgBitmapWidth(HGBitmapFont *f)
{
    return f->layout.width;
}

static int hgBitmapHeight(HGBitmapFont *f)
{
    return f->layout.height;
}

static int hgBitmapFirstColumn(HGBitmapFont *f)
{
    return f->layout.firstColumn;
}

static int hgBitmapBaseline(HGBitmapFont *f)
{
    return f->layout.baseline;
}

static int hgBitmapStartRow(HGBitmapFont *f)
{
    return f->layout.startRow;
}

static int hgBitmapEndRow(HGBitmapFont *f)
{
    return f->layout.endRow;
}

static int hgBitmapLeftRow(HGBitmapFont *f)
{
    return f->layout.leftRow;
}

static int hgBitmapRightRow(HGBitmapFont *f)
{
    return f->layout.rightRow;
}

static int hgBitmapTopColumn(HGBitmapFont *f)
{
    return f->layout.topColumn;
}

static int hgBitmapPixelStep(HGBitmapFont *f)
{
    return 1;
}

static int hgBitmapPixelOffset(HGBitmapFont *f)
{
    return 0;
}

static int hgBitmapAscent(HGBitmapFont *f)
{
    return f->metrics[0];
}

static int hgBitmapDescent(HGBitmapFont *f)
{
    return f->metrics[1];
}

static int hgBitmapLineHeight(HGBitmapFont *f)
{
    return f->metrics[2];
}

static int hgBitmapLeading(HGBitmapFont *f)
{
    return f->metrics[3];
}

static int hgBitmapMaxAscent(HGBitmapFont *f)
{
    return f->metrics[4];
}

static int hgBitmapMaxDescent(HGBitmapFont *f)
{
    return f->metrics[5];
}

static int hgBitmapMaxAdvance(HGBitmapFont *f)
{
    return f->metrics[6];
}

static int hgBitmapKernSize(HGBitmapFont *f)
{
    return 12;
}

static unsigned hgBitmapKernKey(HGBitmapFont *f, int i)
{
    if (f->kerns != 0)
        return (f->kerns[i].key[0] << 16) | f->kerns[i].key[1];
    return (f->kernsX[i].key[0] << 16) | f->kernsX[i].key[1];
}

static int hgBitmapFindGlyph(HGBitmapFont *f, unsigned short ch)
{
    int lo = 0;
    int hi = hgBitmapGlyphCount(f) - 1;
    int mid;
    unsigned code;

    do {
        mid = (lo + hi) / 2;
        code = hgBitmapGlyphCode(f, mid);
        if (code < ch)
            lo = mid + 1;
        else if (code > ch)
            hi = mid - 1;
    } while (code != ch && lo <= hi);
    if (code != ch)
        return -1;
    return mid;
}

static int hgBitmapFindKern(HGBitmapFont *f, unsigned short a, unsigned short b)
{
    unsigned key = (a << 16) | b;
    int lo = 0;
    int hi = f->kernCount - 1;
    int mid;
    unsigned k;

    do {
        mid = (lo + hi) / 2;
        k = hgBitmapKernKey(f, mid);
        if (k < key)
            lo = mid + 1;
        else if (k > key)
            hi = mid - 1;
    } while (k != key && lo <= hi);
    if (k != key)
        return -1;
    return mid;
}

static void hgBitmapSetName(HGBitmapFont *f)
{
    int i = 0;

    f->name = hgAlloc(f->manager->ctx, 256, 0, 0, 0);
    for (; i < 128; i++) {
        f->name[i] = f->params.name[i];
        if (f->params.name[i] == 0) {
            f->nameLength = i;
            break;
        }
    }
}

static int hgBitmapPixel(HGBitmapFont *f, unsigned i)
{
    if ((i & 1) == 0)
        return f->pixels[i >> 1] & 0xf0;
    return (f->pixels[i >> 1] & 0xf) << 4;
}

static void hgBitmapFindGlyphs(HGBitmapFont *f, unsigned char *codes, int n)
{
    int i, p = 0;
    int column = hgBitmapFirstColumn(f);
    int k = 0;
    int width = hgBitmapWidth(f);
    int j, start, end, top;

    f->maxHeight = hgBitmapHeight(f);
    f->glyphs = hgAlloc(f->manager->ctx, n * sizeof(HGBitmapGlyph), 0, 0, 0);
    for (i = 0; i < n; i++) {
        f->glyphs[i].code = codes[p] | (codes[p + 1] << 8);
        p += 2;
    }
    start = -1;
    end = -1;
    for (i = 0; i < n; i++) {
        while (column < hgBitmapWidth(f)) {
            if (hgBitmapPixel(f, column + hgBitmapStartRow(f) * width) > 0)
                start = column;
            if (hgBitmapPixel(f, column + hgBitmapEndRow(f) * width) > 0) {
                end = column;
                break;
            }
            column++;
        }
        column++;
        f->glyphs[k].x = start;
        f->glyphs[k].y = hgBitmapBaseline(f);
        f->glyphs[k].width = end - start + 1;
        f->glyphs[k].height = hgBitmapHeight(f) - hgBitmapBaseline(f);
        for (j = end; j >= 0; j--) {
            if (hgBitmapPixel(f, j + hgBitmapLeftRow(f) * width) > 0) {
                f->glyphs[k].left = f->glyphs[k].x - j - 1;
                break;
            }
        }
        for (j = start; j < hgBitmapWidth(f); j++) {
            if (hgBitmapPixel(f, j + hgBitmapRightRow(f) * width) > 0) {
                f->glyphs[k].advance = j - f->glyphs[k].x;
                break;
            }
        }
        if (f->glyphs[k].width > f->maxWidth)
            f->maxWidth = f->glyphs[k].width;
        k++;
    }
    top = 0;
    for (j = 0; j < f->maxHeight; j++) {
        if (hgBitmapPixel(f, hgBitmapTopColumn(f) + width * j * hgBitmapPixelStep(f)) > 0)
            top = j - hgBitmapBaseline(f) + 1;
    }
    f->top = top;
}

static void hgBitmapScan(HGBitmapFont *f, HGBitmapFont *file)
{
    int off = 0;
    char tag[5];
    int size;
    register char end __asm__ ("r2");

    f->scanned = 1;
    for (;;) {
        if (hgBitmapRead(tag, 1, 4, file) != 4) {
            if (file == 0)
                hgError(f->manager->ctx, 4, "font file read error");
            else if (!hgBitmapMore(file) && hgBitmapError(file))
                perror("font file error");
            break;
        }
        end = 0;
        tag[4] = end;
        if (hgBitmapRead(&size, 1, 4, file) != 4) {
            if (file == 0)
                hgError(f->manager->ctx, 4, "font file read error");
            else if (!hgBitmapMore(file) && hgBitmapError(file))
                perror("font file error");
            break;
        }
        if (strcmp(tag, "FONT") == 0) {
            f->fontOffset = off;
            off += 12;
            hgBitmapSeek(file, 4, 1);
            continue;
        }
        if (strcmp(tag, "PARA") == 0)
            f->paramOffset = off;
        else if (strcmp(tag, "METR") == 0)
            f->metricsOffset = off;
        else if (strcmp(tag, "GLYP") == 0)
            f->glyphOffset = off;
        else if (strcmp(tag, "RWFM") == 0)
            f->layoutOffset = off;
        else if (strcmp(tag, "RWDT") == 0)
            f->dataOffset = off;
        else if (strcmp(tag, "RWD4") == 0)
            f->data4Offset = off;
        else if (strcmp(tag, "KERN") == 0)
            f->kernOffset = off;
        else if (strcmp(tag, "KERH") == 0)
            f->kernXOffset = off;
        off += size + 8;
        hgBitmapSeek(file, size, 1);
    }
}

static void hgBitmapLoadParams(HGBitmapFont *f, HGBitmapFont *file, int off)
{
    if (off < 0 || file == 0)
        return;
    hgBitmapSeek(file, off + 8, 0);
    hgBitmapRead(&f->params, 1, sizeof(f->params), file);
}

static void hgBitmapLoadMetrics(HGBitmapFont *f, HGBitmapFont *file, int off)
{
    if (off < 0 || file == 0)
        return;
    hgBitmapSeek(file, off + 8, 0);
    hgBitmapRead(&f->metrics, 1, sizeof(f->metrics), file);
}

static void hgBitmapLoadGlyphCount(HGBitmapFont *f, HGBitmapFont *file, int off)
{
    if (off < 0 || file == 0)
        return;
    hgBitmapSeek(file, off + 8, 0);
    hgBitmapRead(&f->glyphCount, 1, sizeof(f->glyphCount), file);
}

static void hgBitmapLoadLayout(HGBitmapFont *f, HGBitmapFont *file, int off)
{
    if (off < 0 || file == 0)
        return;
    hgBitmapSeek(file, off + 8, 0);
    hgBitmapRead(&f->layout, 1, sizeof(f->layout), file);
}

static void hgBitmapLoadPixels(HGBitmapFont *f, HGBitmapFont *file, int off)
{
    int size;

    if (off < 0 || file == 0)
        return;
    hgBitmapSeek(file, off + 4, 0);
    hgBitmapRead(&size, 1, 4, file);
    f->pixels = hgAlloc(f->manager->ctx, size, 0, 0, 0);
    hgBitmapRead(f->pixels, 1, size, file);
}

static void hgBitmapLoadKerns(HGBitmapFont *f, HGBitmapFont *file, int off)
{
    int size;

    if (off < 0 || file == 0)
        return;
    hgBitmapSeek(file, off + 4, 0);
    hgBitmapRead(&size, 1, 4, file);
    hgBitmapRead(&f->kerning, 1, sizeof(f->kerning), file);
    size -= sizeof(f->kerning);
    f->kerns = hgAlloc(f->manager->ctx, size, 0, 0, 0);
    hgBitmapRead(f->kerns, 1, size, file);
    f->kernCount = size / hgBitmapKernSize(f);
}

static void hgBitmapLoadKernsX(HGBitmapFont *f, HGBitmapFont *file, int off)
{
    int size;

    if (off < 0 || file == 0)
        return;
    hgBitmapSeek(file, off + 4, 0);
    hgBitmapRead(&size, 1, 4, file);
    hgBitmapRead(&f->kerning, 1, sizeof(f->kerning), file);
    size -= sizeof(f->kerning);
    f->kernsX = hgAlloc(f->manager->ctx, size, 0, 0, 0);
    hgBitmapRead(f->kernsX, 1, size, file);
    f->kernCount = size / hgBitmapKernSize(f);
}

static int hgBitmapLoad(HGBitmapFont *f, const char *path)
{
    int size = 0;
    FILE *fp;
    void *gz;

    fp = fopen(path, "rb");
    fseek(fp, -4, SEEK_END);
    fread(&size, 1, 4, fp);
    fclose(fp);
    f->stream.data = hgAlloc(f->manager->ctx, size, 0, 0, 0);
    f->stream.size = size;
    gz = gzopen(path, "rb");
    gzread(gz, f->stream.data, size);
    gzclose(gz);
    f->stream.pos = 0;
    if (f == 0) {
        hgError(f->manager->ctx, 4, "cannot open file for reading");
        return 0;
    }
    hgBitmapScan(f, f);
    hgBitmapLoadParams(f, f, f->paramOffset);
    hgBitmapLoadMetrics(f, f, f->metricsOffset);
    hgBitmapLoadGlyphCount(f, f, f->glyphOffset);
    hgBitmapLoadLayout(f, f, f->layoutOffset);
    hgBitmapSetName(f);
    f->file = f;
    return 1;
}

static void hgBitmapLoadGlyphs(HGBitmapFont *f)
{
    int size;
    unsigned char *codes;

    if (f->pixels != 0 || f->file == 0)
        return;
    hgBitmapLoadPixels(f, f->file, f->dataOffset);
    hgBitmapLoadPixels(f, f->file, f->data4Offset);
    hgBitmapLoadKerns(f, f->file, f->kernOffset);
    hgBitmapLoadKernsX(f, f->file, f->kernXOffset);
    size = f->glyphCount * 2;
    codes = hgAlloc(f->manager->ctx, size, 0, 0, 0);
    hgBitmapSeek(f->file, f->glyphOffset + hgBitmapCountSize(f) + 8, 0);
    hgBitmapRead(codes, 1, size, f->file);
    hgBitmapFindGlyphs(f, codes, f->glyphCount);
    hgFree(f->manager->ctx, codes);
    hgBitmapClose(f->file);
    f->file = 0;
}

static void hgBitmapFontDestroy(HGBitmapFont *f)
{
    if (f->name != 0) {
        hgFree(f->manager->ctx, f->name);
        f->name = 0;
    }
    if (f->pixels != 0) {
        hgFree(f->manager->ctx, f->pixels);
        f->pixels = 0;
    }
    if (f->unk10 != 0) {
        hgFree(f->manager->ctx, f->unk10);
        f->unk10 = 0;
    }
    if (f->glyphs != 0) {
        hgFree(f->manager->ctx, f->glyphs);
        f->glyphs = 0;
    }
    if (f->kerns != 0) {
        hgFree(f->manager->ctx, f->kerns);
        f->kerns = 0;
    }
    if (f->kernsX != 0) {
        hgFree(f->manager->ctx, f->kernsX);
        f->kerns = 0;
    }
    if (f->file != 0) {
        hgBitmapClose(f->file);
        f->file = 0;
    }
    if (f->bitmap != 0) {
        hgFree(f->manager->ctx, f->bitmap);
        f->bitmap = 0;
    }
    if (f->stream.data != 0) {
        hgFree(f->manager->ctx, f->stream.data);
        f->stream.data = 0;
    }
}

static int hgBitmapFontInit(HGBitmapFontManager *m, HGBitmapFont *f, const char *path)
{
    f->manager = m;
    f->name = 0;
    f->nameLength = 0;
    f->style = 0;
    f->next = 0;
    f->unk10 = 0;
    f->maxWidth = 0;
    f->maxHeight = 0;
    f->file = 0;
    f->bitmap = 0;
    f->pixels = 0;
    f->glyphs = 0;
    f->glyphCount = 0;
    f->kernCount = 0;
    f->kerns = 0;
    f->kernsX = 0;
    f->scanned = 0;
    f->fontOffset = -1;
    f->paramOffset = -1;
    f->metricsOffset = -1;
    f->glyphOffset = -1;
    f->layoutOffset = -1;
    f->dataOffset = -1;
    f->kernOffset = -1;
    f->kernXOffset = -1;
    f->params.size = 0;
    f->params.unk04 = 0;
    f->params.name[0] = 0;
    f->metrics[0] = 0;
    f->metrics[1] = 0;
    f->metrics[2] = 0;
    f->metrics[3] = 0;
    f->metrics[4] = 0;
    f->metrics[5] = 0;
    f->metrics[6] = 0;
    f->layout.width = 0;
    f->layout.height = 0;
    f->layout.firstColumn = 0;
    f->layout.baseline = 0;
    f->layout.startRow = 0;
    f->layout.endRow = 0;
    f->layout.leftRow = 0;
    f->layout.rightRow = 0;
    f->layout.topColumn = 0;
    f->kerning.x = 0;
    f->kerning.y = 0;
    f->stream.data = 0;
    f->stream.pos = 0;
    f->stream.size = 0;
    return hgBitmapLoad(f, path);
}

static void hgBitmapFontManagerInit(HGBitmapFontManager *m, HWGPathList *paths)
{
    HGList *list = 0;
    HGBitmapFont *last = 0;
    HWGPathNode *node = paths->head;
    HGListEntry *entry;
    char *path;

    m->fonts = 0;
    m->count = 0;
    list = hgListCreate(m->ctx);
    if (list == 0)
        return;
    while (node != 0) {
        path = hgPathNormalize(node->path, list->ctx);
        if (path == 0)
            break;
        hgListScan(list, path, 2, ".font.gz");
        entry = list->head;
        while (entry != 0) {
            HGBitmapFont *font = hgAlloc(m->ctx, sizeof(HGBitmapFont), 0, 0, 0);

            if (font == 0)
                break;
            if (hgBitmapFontInit(m, font, hgStrConcat(path, entry->name, m->ctx))) {
                HGBitmapFont *f = m->fonts;
                int found = 0;

                while (f != 0) {
                    if (hgCharsEqual(f->name, f->nameLength, font->name, font->nameLength) && f->style == font->style &&
                        f->params.size == font->params.size) {
                        hgBitmapFontDestroy(font);
                        hgFree(m->ctx, font);
                        found = 1;
                        break;
                    }
                    f = f->next;
                }
                if (found) {
                    entry = entry->next;
                    continue;
                }
                if (last != 0)
                    last->next = font;
                else
                    m->fonts = font;
            } else {
                hgBitmapFontDestroy(font);
                hgFree(m->ctx, font);
                entry = entry->next;
                continue;
            }
            last = font;
            entry = entry->next;
            m->count++;
        }
        hgFree(m->ctx, path);
        node = node->next;
    }
    hgListDestroy(list);
}

HGBitmapFontManager *hgBitmapFontManagerCreate(void *ctx, int n, HWGPathList *paths)
{
    HGBitmapFontManager *m = hgAlloc(ctx, sizeof(HGBitmapFontManager), 0, 0, 0);

    if (m == 0)
        return 0;
    m->ctx = ctx;
    m->resolution = n;
    hgBitmapFontManagerInit(m, paths);
    if (m->count == 0) {
        hgFree(ctx, m);
        return 0;
    }
    return m;
}

static void hgBitmapFontManagerDestroy(HGBitmapFontManager *m)
{
    HGBitmapFont *f = m->fonts;

    while (f != 0) {
        HGBitmapFont *c = f;

        f = f->next;
        hgBitmapFontDestroy(c);
        hgFree(m->ctx, c);
    }
    hgFree(m->ctx, m);
}

static HGBitmapFont *hgBitmapFontOpen(HGBitmapFontManager *m, const unsigned short *name, int n, int style, int pixels)
{
    int size = pixels;
    HGBitmapFont *f = m->fonts;

    while (f != 0) {
        if (hgCharsEqual(f->name, f->nameLength, name, n) && f->style == style && f->params.size == size) {
            hgBitmapLoadGlyphs(f);
            return f;
        }
        f = f->next;
    }
    return 0;
}

static const unsigned short *hgBitmapFontFamilyName(HGBitmapFont *f, int *len)
{
    *len = f->nameLength;
    return f->name;
}

static int hgBitmapFontStyle(HGBitmapFont *f)
{
    return f->style;
}

static void hgBitmapFontSetSize(HGBitmapFont *f, int size)
{
}

static void hgBitmapFontGetMetrics(HGBitmapFont *f, int *m)
{
    m[0] = hgBitmapAscent(f);
    m[1] = hgBitmapDescent(f);
    m[2] = hgBitmapLineHeight(f);
    m[3] = hgBitmapLeading(f);
    m[4] = hgBitmapMaxAscent(f);
    m[5] = hgBitmapMaxDescent(f);
    m[6] = hgBitmapMaxAdvance(f);
}

static void hgBitmapFontGetMaxGlyph(HGBitmapFont *f, int *w, int *h)
{
    if (w != 0)
        *w = f->maxWidth;
    if (h != 0)
        *h = f->maxHeight;
}

static int hgBitmapFontKerning(HGBitmapFont *f, short a, short b, float *kx, float *ky)
{
    int i = hgBitmapFindKern(f, a, b);

    if (i != -1) {
        if (f->kerns != 0) {
            if (kx != 0)
                *kx = f->kerns[i].x;
            if (ky != 0)
                *ky = f->kerns[i].y;
        } else {
            if (kx != 0)
                *kx = f->kernsX[i].x;
            if (ky != 0)
                *ky = 0.0f;
        }
    } else {
        if (kx != 0)
            *kx = f->kerning.x;
        if (ky != 0)
            *ky = f->kerning.y;
    }
    return 1;
}

static int hgBitmapFontRender(HGBitmapFont *f, short ch, void **bitmap, HWGGlyph *g)
{
    int i = hgBitmapFindGlyph(f, ch);
    int step = hgBitmapPixelStep(f);
    int offset = hgBitmapPixelOffset(f);
    int pitch = hgBitmapWidth(f);
    int w, h, x, y, size;

    if (i == -1) {
        if (ch != 0)
            return hgBitmapFontRender(f, 0, bitmap, g);
        w = 0;
        h = 0;
    } else {
        w = hgBitmapGlyphWidth(f, i);
        h = hgBitmapGlyphHeight(f, i);
    }
    size = w * h;
    if (w > 0 && h > 0)
        f->bitmap = hgAlloc(f->manager->ctx, size, 0, 0, 0);
    else
        f->bitmap = 0;
    if (i != -1) {
        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                f->bitmap[y * w + x] =
                    hgBitmapPixel(f, ((y + hgBitmapGlyphY(f, i)) * pitch + (x + hgBitmapGlyphX(f, i))) * step + offset);
            }
        }
    }
    if (g != 0) {
        if (i != -1)
            g->left = hgBitmapGlyphLeft(f, i);
        else
            g->left = 0;
        g->top = f->top;
        if (i != -1)
            g->advance = hgBitmapGlyphAdvance(f, i);
        else
            g->advance = 0.0f;
        g->advanceY = 0.0f;
        g->w = w;
        g->h = h;
    }
    if (bitmap != 0)
        *bitmap = f->bitmap;
    return 1;
}

static void hgBitmapFontFreeBitmap(HGBitmapFont *f)
{
    if (f->bitmap != 0) {
        hgFree(f->manager->ctx, f->bitmap);
        f->bitmap = 0;
    }
}

static HWGFontFunctions hgBitmapFontFunctions = {
    (void *(*)(void *, int, void *))hgBitmapFontManagerCreate,
    (void (*)(void *))hgBitmapFontManagerDestroy,
    (const jchar *(*)(void *, int *))hgBitmapFontFamilyName,
    (int (*)(void *))hgBitmapFontStyle,
    (void *(*)(void *, const jchar *, int, int, int))hgBitmapFontOpen,
    (void (*)(void *, int))hgBitmapFontSetSize,
    (void (*)(void *, int *))hgBitmapFontGetMetrics,
    (void (*)(void *, int *, int *))hgBitmapFontGetMaxGlyph,
    (int (*)(void *, short, short, float *, float *))hgBitmapFontKerning,
    (int (*)(void *, short, void **, struct HWGGlyph *))hgBitmapFontRender,
    (void (*)(void *))hgBitmapFontFreeBitmap,
};

HWGFontFunctions *hgBitmapFontGetFunctions(void)
{
    return &hgBitmapFontFunctions;
}
