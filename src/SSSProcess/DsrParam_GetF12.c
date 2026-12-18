/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct DsrParamData {
    char pad0[12];
    int f12;
};

int DsrParam_GetF12(struct DsrParamData *d) __asm__("FUN_0810466c");

int DsrParam_GetF12(struct DsrParamData *d)
{
    int r = 0;

    if (d != 0)
        r = d->f12;
    return r;
}
