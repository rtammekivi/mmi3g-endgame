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

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x28 - 0x1c];
    struct GPhoneReq req;
    char pad34[0xc0 - 0x34];
    struct GPhoneParam param;
    char padfc[0x274 - 0xfc];
    int err;
};

extern char empty[] __asm__("d_08355796+2");

int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneSrv_SetImsi(struct GPhoneSrv *s, const char *str) __asm__("FUN_0815bab0");
int GPhoneSrv_SetStrB(struct GPhoneSrv *s, const char *str) __asm__("FUN_0815ba78");
int GPhoneSrv_SetStrC(struct GPhoneSrv *s, const char *str) __asm__("FUN_0815ba40");

void AC75_SimInfoDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168bc0");

void AC75_SimInfoDone(struct AC75 *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    struct GPhoneParam *param = &d->param;

    switch (status) {
    case 0:
        switch (req->code) {
        case 46:
            GPhoneSrv_SetImsi(d->srv, req->arg);
            break;
        case 45:
            GPhoneSrv_SetStrB(d->srv, req->arg);
            break;
        case 50:
            GPhoneSrv_SetStrC(d->srv, req->arg);
            break;
        }
        GPhoneSrv_Complete(d->srv, req, param);
        break;
    case 1:
        switch (req->code) {
        case 46:
            if (GPhoneSrv_GetState(d->srv) == 2)
                GPhoneSrv_SetImsi(d->srv, empty);
            break;
        case 45:
            if (GPhoneSrv_GetState(d->srv) == 2)
                GPhoneSrv_SetStrB(d->srv, empty);
            break;
        case 50:
            if (GPhoneSrv_GetState(d->srv) == 2)
                GPhoneSrv_SetStrC(d->srv, empty);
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
