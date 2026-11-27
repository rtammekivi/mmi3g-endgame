/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct IphoneMap {
    int key;
    int val;
};

struct Iphone {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct IphoneMap iphone_job_handlers[] __asm__("d_083b2c05+0x265f");
extern const struct IphoneMap iphone_req_handlers[] __asm__("d_083b2c05+0x259f");

int Iphone_MapLookup(int key, const struct IphoneMap *m) __asm__("FUN_0819977c");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void Iphone_IsSupported(struct Iphone *d, struct GPhoneReq *req) __asm__("FUN_0819ac20");

void Iphone_IsSupported(struct Iphone *d, struct GPhoneReq *req)
{
    if (Iphone_MapLookup(req->arg, iphone_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (Iphone_MapLookup(req->arg, iphone_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
