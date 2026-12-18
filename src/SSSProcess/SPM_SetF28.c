/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SPMData {
    char pad0[8];
    int f8;
    char pad12[16];
    int f28;
};

int SPM_SetF28(struct SPMData *d, int v) __asm__("FUN_080758a8");

int SPM_SetF28(struct SPMData *d, int v)
{
    int r = 0;

    if (d != 0) {
        d->f28 = v;
        r = 1;
    }
    return r;
}

int SPM_GetF8(struct SPMData *d) __asm__("FUN_080758c0");

int SPM_GetF8(struct SPMData *d)
{
    int r = 0;

    if (d != 0)
        r = d->f8;
    return r;
}
