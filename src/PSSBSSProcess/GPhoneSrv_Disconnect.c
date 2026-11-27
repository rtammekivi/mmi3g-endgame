/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct GPhoneSrvLink {
    char pad0[0x24];
    int (*close)(void *ctx);
    char pad28[0x2c - 0x28];
    void *ctx;
};

struct GPhoneSrv {
    void *phone;
    char pad4[0x8 - 0x4];
    unsigned init : 1;
    unsigned connected : 1;
    unsigned : 30;
    char padc[0x1bbc - 0xc];
    struct GPhoneSrvLink link;
    char pad1bec[0x2c44 - 0x1bec];
    int pending;
};

void GPhoneSrv_Reset(struct GPhoneSrv *s) __asm__("FUN_0815c784");
int GPhone_Dispatch(void *g, struct GPhoneReq *req, int status, int arg) __asm__("FUN_08158dd4");

int GPhoneSrv_Disconnect(struct GPhoneSrv *d) __asm__("FUN_0815ccb0");

int GPhoneSrv_Disconnect(struct GPhoneSrv *d)
{
    int ret;

    if (d == 0)
        return -9999;
    if (!d->connected)
        ret = -100;
    else {
        d->connected = 0;
        ret = d->link.close(d->link.ctx);
        if (d->pending)
            GPhone_Dispatch(d->phone, (struct GPhoneReq *)&d->pending, 1, 0);
        GPhoneSrv_Reset(d);
    }
    return ret;
}
