/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv {
    char pad0[0x2c90];
    char calls[0x3684 - 0x2c90];
};

int GPhoneSrv_GetCalls(struct GPhoneSrv *d, void **out) __asm__("FUN_0815b9e2");

int GPhoneSrv_GetCalls(struct GPhoneSrv *d, void **out)
{
    int ret = 0;

    if (d == 0)
        return -9999;
    if (out == 0)
        ret = -201;
    else
        *out = d->calls;
    return ret;
}
