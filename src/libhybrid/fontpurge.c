extern void T2K_PurgeMemory(void *t, int flag, int *err);

typedef struct HGFontFace {
    char pad[0x42c];
    void *scaler;
    char pad2[12];
    struct {
        int unk00;
        int dirty;
    } cache;
} HGFontFace;

void hgFontFreeBitmap(HGFontFace *f)
{
    if (f->cache.dirty != 0) {
        int err = 0;

        T2K_PurgeMemory(f->scaler, 1, &err);
        f->cache.dirty = 0;
    }
}
