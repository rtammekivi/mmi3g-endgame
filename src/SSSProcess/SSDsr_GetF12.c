/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SSDsrData {
    char pad0[12];
    int f12;
};

int SSDsr_GetF12(struct SSDsrData *d) __asm__("FUN_080e6468");

int SSDsr_GetF12(struct SSDsrData *d)
{
    int r = -1;

    if (d != 0)
        r = d->f12;
    return r;
}
