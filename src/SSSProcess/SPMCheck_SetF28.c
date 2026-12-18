/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SPMCheckData {
    char pad0[8];
    int f8;
    char pad12[16];
    int f28;
    char pad32[8];
    int f40;
    char pad44[8];
    int f52;
};

int SPMCheck_SetF28(struct SPMCheckData *d, int v) __asm__("FUN_08078e50");

int SPMCheck_SetF28(struct SPMCheckData *d, int v)
{
    int r = 0;

    if (d != 0) {
        d->f28 = v;
        r = 1;
    }
    return r;
}

int SPMCheck_GetF8(struct SPMCheckData *d) __asm__("FUN_08078e68");

int SPMCheck_GetF8(struct SPMCheckData *d)
{
    int r = 0;

    if (d != 0)
        r = d->f8;
    return r;
}

int SPMCheck_SetF40(struct SPMCheckData *d, int v) __asm__("FUN_08078e7e");

int SPMCheck_SetF40(struct SPMCheckData *d, int v)
{
    int r = 0;

    if (d != 0) {
        d->f40 = v;
        r = 1;
    }
    return r;
}

int SPMCheck_SetF52(struct SPMCheckData *d, int v) __asm__("FUN_08078e96");

int SPMCheck_SetF52(struct SPMCheckData *d, int v)
{
    int r = 0;

    if (d != 0) {
        d->f52 = v;
        r = 1;
    }
    return r;
}

int SPMCheck_GetF52(struct SPMCheckData *d) __asm__("FUN_08078eae");

int SPMCheck_GetF52(struct SPMCheckData *d)
{
    int r = 3;

    if (d != 0)
        r = d->f52;
    return r;
}
