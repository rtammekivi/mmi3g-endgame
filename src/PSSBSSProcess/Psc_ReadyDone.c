/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void **data, int len) __asm__("FUN_0815b2d0");

void Psc_ReadyDone(struct Psc *d, unsigned int status) __asm__("FUN_08180f94");

void Psc_ReadyDone(struct Psc *d, unsigned int status)
{
    void *data;

    if (status == 0)
        GPhoneSrv_SendData(d->srv, 20, &data, 0);
}
