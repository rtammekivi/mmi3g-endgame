/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct HfpMap {
    int key;
    int val;
};

struct Hfp {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct HfpMap hfp_job_handlers[] __asm__("d_083b2c05+147");
extern const struct HfpMap hfp_req_handlers[] __asm__("d_083b2c05+3");

int Hfp_MapLookup(int key, const struct HfpMap *m) __asm__("FUN_0816f3d0");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void Hfp_IsSupported(struct Hfp *d, struct GPhoneReq *req) __asm__("FUN_0817061c");

void Hfp_IsSupported(struct Hfp *d, struct GPhoneReq *req)
{
    if (Hfp_MapLookup(req->arg, hfp_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (Hfp_MapLookup(req->arg, hfp_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
