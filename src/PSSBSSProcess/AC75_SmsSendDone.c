/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x74 - 0x1c];
    struct GPhoneReq req;
    char pad80[0xfc - 0x80];
    struct GPhoneParam param;
    char pad138[0x278 - 0x138];
    int err;
    unsigned int cms;
    unsigned int retry;
    char pad284[0x1370 - 0x284];
    char sms[4];
};

int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int FUN_081a8720(void *s, struct GPhoneReq *req, void (*cb)(struct AC75 *, unsigned int), struct AC75 *d) __asm__("FUN_081a8720");

void AC75_SmsSendDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168af4");

void AC75_SmsSendDone(struct AC75 *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    struct GPhoneParam *param = &d->param;

    switch (status) {
    case 0:
        GPhoneSrv_Complete(d->srv, req, param);
        break;
    case 1:
        if ((d->cms == 41 || d->cms == 42) && d->retry++ < 2)
            FUN_081a8720(d->sms, req, AC75_SmsSendDone, d);
        else
            GPhoneSrv_Dispatch(d->srv, req, 3, d->err);
        break;
    case 2:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    default:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    }
}
