/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    unsigned int type;
};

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
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void Psc_GetParam(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_08182648");

void Psc_GetParam(struct Psc *d, struct GPhoneReq *req)
{
    struct GPhoneParam param;

    param.type = req->type;
    Psc_ReadParam(d, &param);
    if (param.type <= 32)
        GPhoneSrv_Complete(d->srv, req, &param);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
