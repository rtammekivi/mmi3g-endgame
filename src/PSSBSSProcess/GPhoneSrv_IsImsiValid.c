/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneSrvIo {
    void *h;
    char pad4[0x30 - 0x4];
    int (*read)(void *h, char *buf, int len, int ch);
};

struct GPhoneSrv {
    void *phone;
    int type;
    char pad8[0xc - 0x8];
    struct GPhoneSrvIo *io;
    char pad10[0x1bc4 - 0x10];
    char model[0x1bd0 - 0x1bc4];
    char revision[0x40a0 - 0x1bd0];
    int mode;
    int state;
    int simState;
    char pad40ac[0x40b4 - 0x40ac];
    int signal;
    char pad40b8[0x40bc - 0x40b8];
    int regState;
    char pad40c0[0x4100 - 0x40c0];
    int activity;
    char pad4104[0x410c - 0x4104];
    char imsi[0x4190 - 0x410c];
    int imsiValid;
    char imei[0x4218 - 0x4194];
    int imeiValid;
    char scid[0x4250 - 0x421c];
    int scidValid;
};

int GPhoneSrv_IsImsiValid(struct GPhoneSrv *d) __asm__("FUN_0815b3f8");
int GPhoneSrv_IsImeiValid(struct GPhoneSrv *d) __asm__("FUN_0815b40c");
int GPhoneSrv_IsScidValid(struct GPhoneSrv *d) __asm__("FUN_0815b420");
char *GPhoneSrv_GetImsi(struct GPhoneSrv *d) __asm__("FUN_0815b434");
char *GPhoneSrv_GetImei(struct GPhoneSrv *d) __asm__("FUN_0815b448");
char *GPhoneSrv_GetScid(struct GPhoneSrv *d) __asm__("FUN_0815b45c");
int GPhoneSrv_Read(struct GPhoneSrv *d, char *buf, int len, int ch) __asm__("FUN_0815b470");

int GPhoneSrv_IsImsiValid(struct GPhoneSrv *d)
{
    return d->imsiValid;
}

int GPhoneSrv_IsImeiValid(struct GPhoneSrv *d)
{
    return d->imeiValid;
}

int GPhoneSrv_IsScidValid(struct GPhoneSrv *d)
{
    return d->scidValid;
}

char *GPhoneSrv_GetImsi(struct GPhoneSrv *d)
{
    return d->imsi;
}

char *GPhoneSrv_GetImei(struct GPhoneSrv *d)
{
    return d->imei;
}

char *GPhoneSrv_GetScid(struct GPhoneSrv *d)
{
    return d->scid;
}

int GPhoneSrv_Read(struct GPhoneSrv *d, char *buf, int len, int ch)
{
    return d->io->read(d->io->h, buf, len, ch);
}
