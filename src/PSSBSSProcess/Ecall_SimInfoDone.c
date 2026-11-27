/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

struct GPhoneReq {
    int id;
    unsigned int code;
    void *arg;
};

struct Ecall {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x14 - 0x8];
    struct GPhoneReq req;
    char pad20[0x60 - 0x20];
    struct GPhoneParam param;
    char pad9c[0x1c8 - 0x9c];
    int err;
};

extern char empty[] __asm__("d_08359f9f+1");

int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneSrv_SetImsi(struct GPhoneSrv *s, const char *str) __asm__("FUN_0815bab0");
int GPhoneSrv_SetStrB(struct GPhoneSrv *s, const char *str) __asm__("FUN_0815ba78");

void Ecall_SimInfoDone(struct Ecall *d, unsigned int status) __asm__("FUN_0819f5b0");

void Ecall_SimInfoDone(struct Ecall *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    struct GPhoneParam *param = &d->param;

    switch (status) {
    case 0:
        switch (d->req.code) {
        case 46:
            GPhoneSrv_SetImsi(d->srv, d->req.arg);
            break;
        case 45:
            GPhoneSrv_SetStrB(d->srv, d->req.arg);
            break;
        }
        GPhoneSrv_Complete(d->srv, req, param);
        break;
    case 1:
        switch (d->req.code) {
        case 46:
            if (GPhoneSrv_GetState(d->srv) == 2)
                GPhoneSrv_SetImsi(d->srv, empty);
            break;
        case 45:
            if (GPhoneSrv_GetState(d->srv) == 2)
                GPhoneSrv_SetStrB(d->srv, empty);
            break;
        }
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
