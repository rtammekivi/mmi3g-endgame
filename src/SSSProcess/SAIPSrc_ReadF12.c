/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SAIPSrcData {
    char pad0[12];
    int f12;
};

int SAIPSrc_ReadF12(struct SAIPSrcData *d, int *v) __asm__("FUN_0809aa24");

int SAIPSrc_ReadF12(struct SAIPSrcData *d, int *v)
{
    int r = 1;

    if (d == 0 || v == 0)
        r = 4;
    else
        *v = d->f12;
    return r;
}
