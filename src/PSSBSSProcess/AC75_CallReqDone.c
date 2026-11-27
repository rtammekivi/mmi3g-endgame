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
    char pad138[0x118c - 0x138];
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int : 24;
    char pad1190[0x11d0 - 0x1190];
    int f11d0;
    char pad11d4[0x1294 - 0x11d4];
    int f1294;
};

int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void AC75_CallReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168cd0");

void AC75_CallReqDone(struct AC75 *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    struct GPhoneParam *param = &d->param;

    if (d->f11d0 != 0) {
        d->f11d0 = 0;
        d->b5 = 0;
        d->b7 = 0;
        d->b3 = 0;
        d->b4 = 0;
        d->f1294 = 12;
    }
    switch (status) {
    case 0:
        GPhoneSrv_Complete(d->srv, req, param);
        break;
    case 1:
        GPhoneSrv_Dispatch(d->srv, req, 3, 0);
        break;
    case 2:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    default:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    }
}
