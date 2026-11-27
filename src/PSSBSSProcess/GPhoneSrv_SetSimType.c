/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneSrv {
    char pad0[0x4108];
    int simType;
};

int GPhoneSrv_SetSimType(struct GPhoneSrv *s, int type) __asm__("FUN_0815c8e4");

int GPhoneSrv_SetSimType(struct GPhoneSrv *s, int type)
{
    if (s == 0)
        return -9999;
    s->simType = type;
    return 0;
}
