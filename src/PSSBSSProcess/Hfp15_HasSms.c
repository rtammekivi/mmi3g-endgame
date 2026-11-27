/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneModel {
    int f0;
    int type;
};

struct Hfp15 {
    void *phone;
    struct GPhoneSrv *srv;
};

struct GPhoneModel *GPhoneSrv_GetModel(struct GPhoneSrv *d) __asm__("FUN_0815b360");

int Hfp15_HasSms(struct Hfp15 *d) __asm__("FUN_0818ca58");

int Hfp15_HasSms(struct Hfp15 *d)
{
    int ret = 0;
    struct GPhoneModel *m;

    if (d == 0)
        return -9999;
    m = GPhoneSrv_GetModel(d->srv);
    if (m->f0 == 4 && m->type != 4)
        ret = 1;
    return ret;
}
