#include <stdio.h>
#include <string.h>
#include "hg.h"

typedef struct HGScalerStream {
    char pad[140];
    short platform;
    short encoding;
} HGScalerStream;

typedef struct HGScaler {
    char pad[64];
    int unk40[2];
    int flag;
    char pad2[380 - 76];
    struct {
        int unk0;
        HGScalerStream *font;
    } sfnt;
} HGScaler;

typedef struct HGFaceT {
    int unk00[9];
    int unk24;
    int unk28;
    void *stream;
    HGScaler *scaler;
    void *sfnt;
    void *mem;
    void *buf;
} HGFaceT;

typedef struct HGFaceLinks {
    int unk00;
    int unk04;
    struct HGFace *next;
} HGFaceLinks;

typedef struct HGFace {
    struct {
        void *ctx;
    } *manager;
    unsigned short *name;
    int nameLength;
    int style;
    int size;
    const char *path;
    FILE *file;
    int pos;
    char pad[1020 - 32];
    HGFaceT t;
    HGFaceLinks l;
} HGFace;

extern int hgFontNameGet(HGFace *f, int id, unsigned short **out, int *outLen);
extern int hgFontNameContains(const unsigned short *word, const unsigned short *name) __asm__("FUN_0000652c");
extern int hgFontStreamRead(void *f, void *buf, int off, int len) __attribute__((visibility("hidden")));
extern const char hgFontReadError[] __attribute__((visibility("hidden")));
extern const char hgFontReadMode[] __attribute__((visibility("hidden")));
extern const unsigned short hgFontItalic[] __asm__("d_00047948") __attribute__((visibility("hidden")));
extern const unsigned short hgFontBold[] __asm__("d_00047956") __attribute__((visibility("hidden")));

extern void *tsi_NewMemhandler(int *err);
extern void *New_NonRamInputStream(void *mem, void *id, void *read, int size, int *err);
extern int FF_FontTypeFromStream(void *stream, int *err);
extern void *FF_New_sfntClass(void *mem, int type, int index, void *stream, void *a, void *b, int *err);
extern HGScaler *NewT2K(void *mem, void *sfnt, int *err);

int hgFontFaceInit(void *manager, HGFace *f, const char *path)
{
    void *ctx = *(void **)manager;
    char message[256];
    int err = 0;
    unsigned short *name;
    int nameLength;
    int size;
    int type = 0;

    f->manager = manager;
    f->pos = 0;
    f->t.mem = 0;
    f->l.next = 0;
    f->style = 0;
    f->file = 0;
    f->t.stream = 0;
    f->t.sfnt = 0;
    f->t.scaler = 0;
    f->name = 0;
    f->t.unk28 = 0;
    f->t.unk24 = -1;
    f->t.buf = 0;
    f->l.unk00 = 0;
    f->l.unk04 = 0;
    f->nameLength = 0;
    f->size = 0;
    f->path = path;
    f->t.mem = tsi_NewMemhandler(&err);
    if (f->t.mem == 0 || err != 0) {
        f->t.mem = 0;
        return 0;
    }
    f->file = 0;
    f->file = fopen(f->path, hgFontReadMode);
    if (f->file == 0)
        {
        hgError(f->manager->ctx, 6, hgFontReadError);
        return;
    }
    fseek(f->file, 0, 2);
    size = ftell(f->file);
    f->t.stream = New_NonRamInputStream(f->t.mem, f, hgFontStreamRead, size, &err);
    fclose(f->file);
    f->file = 0;
    if (err != 0) {
        f->t.mem = 0;
        f->t.stream = 0;
        return 0;
    }
    type = FF_FontTypeFromStream(f->t.stream, &err);
    if (err != 0) {
        f->t.mem = 0;
        f->t.stream = 0;
        return 0;
    }
    if (type == -1)
        return 0;
    f->t.sfnt = FF_New_sfntClass(f->t.mem, type, 0, f->t.stream, 0, 0, &err);
    if (err != 0) {
        f->t.mem = 0;
        f->t.stream = 0;
        f->t.sfnt = 0;
        return 0;
    }
    f->t.scaler = NewT2K(f->t.mem, f->t.sfnt, &err);
    if (err != 0) {
        f->t.mem = 0;
        f->t.stream = 0;
        f->t.sfnt = 0;
        f->t.scaler = 0;
        return 0;
    }
    f->t.scaler->sfnt.font->platform = 3;
    f->t.scaler->sfnt.font->encoding = 1;
    f->t.scaler->flag = 1;
    if (!hgFontNameGet(f, 1, &f->name, &f->nameLength))
        return 0;
    name = 0;
    nameLength = 0;
    if (!hgFontNameGet(f, 2, &name, &nameLength))
        return 0;
    if (hgFontNameContains(hgFontItalic, name))
        f->style |= 1;
    if (hgFontNameContains(hgFontBold, name))
        f->style |= 2;
    hgFree(ctx, name);
    return 1;
}
