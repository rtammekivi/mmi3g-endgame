/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SAIPSrcData {
    char pad0[20];
    int f20;
};

int SAIPSrc_SetF20(struct SAIPSrcData *d, int v) __asm__("FUN_0809aba8");

int SAIPSrc_SetF20(struct SAIPSrcData *d, int v)
{
    int r = 1;

    if (d == 0 || v == 0)
        r = 4;
    else
        d->f20 = v;
    return r;
}
