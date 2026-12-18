/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct STTSData {
    char pad0[16];
    int f16;
    int f20;
};

int STTS_ReadF16(struct STTSData *d, int *v) __asm__("FUN_080dde58");

int STTS_ReadF16(struct STTSData *d, int *v)
{
    int r = 4;

    if (d != 0) {
        *v = d->f16;
        r = 0;
    }
    return r;
}

int STTS_ReadF20(struct STTSData *d, int *v) __asm__("FUN_080dde72");

int STTS_ReadF20(struct STTSData *d, int *v)
{
    int r = 4;

    if (d != 0) {
        *v = d->f20;
        r = 0;
    }
    return r;
}
