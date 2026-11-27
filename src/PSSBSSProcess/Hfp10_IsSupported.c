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

struct Hfp10 {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct HfpMap hfp10_job_handlers[] __asm__("d_083b2c05+543");
extern const struct HfpMap hfp10_req_handlers[] __asm__("d_083b2c05+399");

int Hfp10_MapLookup(int key, const struct HfpMap *m) __asm__("FUN_08171578");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void Hfp10_IsSupported(struct Hfp10 *h, struct GPhoneReq *req) __asm__("FUN_081723bc");

void Hfp10_IsSupported(struct Hfp10 *h, struct GPhoneReq *req)
{
    if (Hfp10_MapLookup(req->arg, hfp10_job_handlers) != 0)
        GPhoneSrv_Complete(h->srv, req, 0);
    else if (Hfp10_MapLookup(req->arg, hfp10_req_handlers) != 0)
        GPhoneSrv_Complete(h->srv, req, 0);
    else
        GPhoneSrv_Dispatch(h->srv, req, 2, 0);
}
