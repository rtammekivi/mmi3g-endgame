/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneSrv {
    char pad0[0x3688];
    int entryId;
};

int GPhoneSrv_SetLineId(struct GPhoneSrv *d, int id) __asm__("FUN_0815c3e8");

int GPhoneSrv_SetLineId(struct GPhoneSrv *d, int id)
{
    if (d == 0)
        return -9999;
    d->entryId = id;
    return 0;
}
