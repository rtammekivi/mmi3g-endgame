/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct TtsTabData {
    char pad0[48];
    int f48;
    int f52;
};

void TtsTab_SetF48(struct TtsTabData *d, int v) __asm__("FUN_080b26c8");

void TtsTab_SetF48(struct TtsTabData *d, int v)
{
    d->f48 = v;
}

void TtsTab_SetF52(struct TtsTabData *d, int v) __asm__("FUN_080b26d8");

void TtsTab_SetF52(struct TtsTabData *d, int v)
{
    d->f52 = v;
}
