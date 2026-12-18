/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SPMConvertData {
    char pad0[8];
    int f8;
    int f12;
    int f16;
    int f20;
    char pad24[32];
    int f56;
};

int SPMConvert_GetF12(struct SPMConvertData *d) __asm__("FUN_08077f08");

int SPMConvert_GetF12(struct SPMConvertData *d)
{
    int r = 6;

    if (d != 0)
        r = d->f12;
    return r;
}

int SPMConvert_SetF8(struct SPMConvertData *d, int v) __asm__("FUN_08077f1e");

int SPMConvert_SetF8(struct SPMConvertData *d, int v)
{
    int r = 0;

    if (d != 0) {
        d->f8 = v;
        r = 1;
    }
    return r;
}

int SPMConvert_SetF56(struct SPMConvertData *d, int v) __asm__("FUN_08077f36");

int SPMConvert_SetF56(struct SPMConvertData *d, int v)
{
    int r = 1;

    if (d == 0)
        r = 0;
    else
        d->f56 = v;
    return r;
}

int SPMConvert_GetF20(struct SPMConvertData *d) __asm__("FUN_08077f50");

int SPMConvert_GetF20(struct SPMConvertData *d)
{
    int r = 0;

    if (d != 0)
        r = d->f20;
    return r;
}

int SPMConvert_GetF16(struct SPMConvertData *d) __asm__("FUN_08077f66");

int SPMConvert_GetF16(struct SPMConvertData *d)
{
    int r = 0;

    if (d != 0)
        r = d->f16;
    return r;
}
