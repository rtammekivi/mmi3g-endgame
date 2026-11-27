/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv {
    void *phone;
    void **arg;
    unsigned init : 1;
    unsigned : 31;
    char padc[0x4254 - 0xc];
    char log[0x4280 - 0x4254];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneLog_Open(void *log, void *name) __asm__("FUN_0816229c");
char *GPhoneSrv_Status(struct GPhoneSrv *d) __asm__("FUN_0815ab24");
int GPhoneLog_Close(void *log) __asm__("FUN_081622f8");

int GPhoneSrv_Init(struct GPhoneSrv *d, void *phone, void **arg) __asm__("FUN_0815caec");
int GPhoneSrv_DeInit(struct GPhoneSrv *d) __asm__("FUN_0815cb54");

int GPhoneSrv_Init(struct GPhoneSrv *d, void *phone, void **arg)
{
    int ret;

    if (d == 0)
        return -9999;
    ret = -100;
    if (!d->init) {
        StarRec_PAL_memset(d, 0, sizeof(*d));
        d->phone = phone;
        d->arg = arg;
        ret = GPhoneLog_Open(d->log, *arg);
        if (ret != 0)
            ret = -504;
        d->init = 1;
    }
    return ret;
}

int GPhoneSrv_DeInit(struct GPhoneSrv *d)
{
    int ret = 0;

    GPhoneSrv_Status(d);
    if (d == 0)
        return -9999;
    if (!d->init)
        ret = -100;
    else {
        d->init = 0;
        GPhoneLog_Close(d->log);
    }
    return ret;
}
