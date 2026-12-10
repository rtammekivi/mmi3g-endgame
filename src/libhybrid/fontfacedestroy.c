#include "hg.h"

typedef struct HGFaceT {
    int unk00[9];
    int unk24;
    int unk28;
    void *stream;
    void *scaler;
    void *sfnt;
    void *mem;
    void *buf;
} HGFaceT;

typedef struct HGFace {
    struct {
        void *ctx;
    } *manager;
    void *name;
    int unk08[3];
    void *glyphs;
    void *file;
    char pad[1020 - 28];
    HGFaceT t;
} HGFace;

extern void T2K_PurgeMemory(void *t, int a, int *err);
extern void DeleteT2K(void *t, int *err);
extern void FF_Delete_sfntClass(void *s, int *err);
extern void Delete_InputStream(void *s, int *err);
extern int fclose(void *f);
extern void tsi_DeleteMemhandler(void *m);

void hgFontFaceDestroy(HGFace *f)
{
    int err = 0;

    if (f->glyphs != 0) {
        hgFree(f->manager->ctx, f->glyphs);
        f->glyphs = 0;
    }
    if (f->name != 0)
        hgFree(f->manager->ctx, f->name);
    if (f->t.scaler != 0) {
        T2K_PurgeMemory(f->t.scaler, 1, &err);
        DeleteT2K(f->t.scaler, &err);
        f->t.scaler = 0;
    }
    if (f->t.sfnt != 0) {
        FF_Delete_sfntClass(f->t.sfnt, &err);
        f->t.sfnt = 0;
    }
    if (f->t.stream != 0) {
        Delete_InputStream(f->t.stream, &err);
        f->t.stream = 0;
    }
    if (f->file != 0) {
        fclose(f->file);
        f->file = 0;
    }
    if (f->t.mem != 0) {
        tsi_DeleteMemhandler(f->t.mem);
        f->t.mem = 0;
    }
    if (f->t.buf != 0) {
        hgFree(f->manager->ctx, f->t.buf);
        f->t.buf = 0;
    }
}
