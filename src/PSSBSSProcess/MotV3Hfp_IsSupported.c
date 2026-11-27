/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct MotV3HfpMap {
    int key;
    int val;
};

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct MotV3HfpMap motv3hfp_job_handlers[] __asm__("d_083b2c05+0x1e6b");
extern const struct MotV3HfpMap motv3hfp_req_handlers[] __asm__("d_083b2c05+0x1dd3");

int MotV3Hfp_MapLookup(int key, const struct MotV3HfpMap *m) __asm__("FUN_0818e00c");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void MotV3Hfp_IsSupported(struct MotV3Hfp *d, struct GPhoneReq *req) __asm__("FUN_0818f304");

void MotV3Hfp_IsSupported(struct MotV3Hfp *d, struct GPhoneReq *req)
{
    if (MotV3Hfp_MapLookup(req->arg, motv3hfp_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (MotV3Hfp_MapLookup(req->arg, motv3hfp_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
