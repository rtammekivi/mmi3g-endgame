/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SPMResultData {
    char pad0[8];
    int f8;
    int f12;
    int f16;
    int f20;
    char pad24[24];
    int f48;
};

int SPMResult_SetF8(struct SPMResultData *d, int v) __asm__("FUN_080808e4");

int SPMResult_SetF8(struct SPMResultData *d, int v)
{
    int r = 0;

    if (d != 0) {
        d->f8 = v;
        r = 1;
    }
    return r;
}

int SPMResult_GetF12(struct SPMResultData *d) __asm__("FUN_080808fc");

int SPMResult_GetF12(struct SPMResultData *d)
{
    int r = 6;

    if (d != 0)
        r = d->f12;
    return r;
}

int SPMResult_GetF16(struct SPMResultData *d) __asm__("FUN_08080912");

int SPMResult_GetF16(struct SPMResultData *d)
{
    int r = 0;

    if (d != 0)
        r = d->f16;
    return r;
}

int SPMResult_GetF20(struct SPMResultData *d) __asm__("FUN_08080928");

int SPMResult_GetF20(struct SPMResultData *d)
{
    int r = 0;

    if (d != 0)
        r = d->f20;
    return r;
}

int SPMResult_SetF48(struct SPMResultData *d, int v) __asm__("FUN_0808093e");

int SPMResult_SetF48(struct SPMResultData *d, int v)
{
    int r = 1;

    if (d == 0)
        r = 0;
    else
        d->f48 = v;
    return r;
}
