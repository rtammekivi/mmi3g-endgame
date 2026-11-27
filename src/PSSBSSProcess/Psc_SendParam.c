/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
};

void Psc_ReadParam(struct Psc *d, struct GPhoneParam *p) __asm__("FUN_08180ad0");
int GPhoneSrv_SendParam(struct GPhoneSrv *s, struct GPhoneParam *p) __asm__("FUN_0815b2b0");

void Psc_SendParam(struct Psc *d, unsigned int type) __asm__("FUN_08180b98");

void Psc_SendParam(struct Psc *d, unsigned int type)
{
    struct GPhoneParam p;

    p.type = type;
    Psc_ReadParam(d, &p);
    if (p.type <= 32)
        GPhoneSrv_SendParam(d->srv, &p);
}
