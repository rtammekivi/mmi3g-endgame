/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv {
    char pad0[0x410c];
    char imsi[0x4190 - 0x410c];
    int imsiSet;
    char strB[0x4218 - 0x4194];
    int strBSet;
    char strC[0x4250 - 0x421c];
    int strCSet;
};

char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");

int GPhoneSrv_SetStrC(struct GPhoneSrv *d, const char *s) __asm__("FUN_0815ba40");
int GPhoneSrv_SetStrB(struct GPhoneSrv *d, const char *s) __asm__("FUN_0815ba78");
int GPhoneSrv_SetImsi(struct GPhoneSrv *d, const char *s) __asm__("FUN_0815bab0");

int GPhoneSrv_SetStrC(struct GPhoneSrv *d, const char *s)
{
    if (d == 0)
        return -9999;
    StarRec_PAL_strncpy(d->strC, s, 50);
    d->strCSet = 1;
    return 0;
}

int GPhoneSrv_SetStrB(struct GPhoneSrv *d, const char *s)
{
    if (d == 0)
        return -9999;
    StarRec_PAL_strncpy(d->strB, s, 32);
    d->strBSet = 1;
    return 0;
}

int GPhoneSrv_SetImsi(struct GPhoneSrv *d, const char *s)
{
    if (d == 0)
        return -9999;
    StarRec_PAL_strncpy(d->imsi, s, 32);
    d->imsiSet = 1;
    return 0;
}
