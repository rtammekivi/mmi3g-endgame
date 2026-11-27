/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneParam;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    struct GPhoneReq req;
    char pad1c[0x5c - 0x1c];
    char param[4];
};

int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void Mds_ReqDone(struct Mds *d, unsigned int status) __asm__("FUN_08178cf4");

void Mds_ReqDone(struct Mds *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    void *param = d->param;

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
