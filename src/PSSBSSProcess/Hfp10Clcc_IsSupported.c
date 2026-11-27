/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct Hfp10ClccMap {
    int key;
    int val;
};

struct Hfp10Clcc {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct Hfp10ClccMap hfp10clcc_job_handlers[] __asm__("d_083b2c05+0x245b");
extern const struct Hfp10ClccMap hfp10clcc_req_handlers[] __asm__("d_083b2c05+0x23b3");

int Hfp10Clcc_MapLookup(int key, const struct Hfp10ClccMap *m) __asm__("FUN_081964a8");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void Hfp10Clcc_IsSupported(struct Hfp10Clcc *d, struct GPhoneReq *req) __asm__("FUN_08197b64");

void Hfp10Clcc_IsSupported(struct Hfp10Clcc *d, struct GPhoneReq *req)
{
    if (Hfp10Clcc_MapLookup(req->arg, hfp10clcc_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (Hfp10Clcc_MapLookup(req->arg, hfp10clcc_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
