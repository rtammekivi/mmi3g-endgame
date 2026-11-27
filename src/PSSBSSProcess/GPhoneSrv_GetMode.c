/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneSrv {
    void *phone;
    int type;
    char pad8[0x1bc4 - 0x8];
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

void *GPhone_GetInfo(void *g) __asm__("FUN_08158e58");

int GPhoneSrv_GetMode(struct GPhoneSrv *d) __asm__("FUN_0815b300");
void * GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d) __asm__("FUN_0815b314");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");

int GPhoneSrv_GetMode(struct GPhoneSrv *d)
{
    return d->mode;
}

void * GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d)
{
    return GPhone_GetInfo(d->phone);
}

int GPhoneSrv_GetState(struct GPhoneSrv *d)
{
    if (d == 0)
        return 0;
    return d->state;
}
