/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SAIPSrcData {
    char pad0[44];
    int f44;
};

int SAIPSrc_SetF44(int x, struct SAIPSrcData *d, int v) __asm__("FUN_0809ac68");

int SAIPSrc_SetF44(int x, struct SAIPSrcData *d, int v)
{
    int r = 1;

    if (d == 0 || x == 0)
        r = 3;
    else
        d->f44 = v;
    return r;
}
