/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct SieHfpMap {
    int key;
    int val;
};

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct SieHfpMap siehfp_job_handlers[] __asm__("d_083b2c05+0x196b");
extern const struct SieHfpMap siehfp_req_handlers[] __asm__("d_083b2c05+0x1863");

int SieHfp_MapLookup(int key, const struct SieHfpMap *m) __asm__("FUN_0818820c");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void SieHfp_IsSupported(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_08189788");

void SieHfp_IsSupported(struct SieHfp *d, struct GPhoneReq *req)
{
    if (SieHfp_MapLookup(req->arg, siehfp_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (SieHfp_MapLookup(req->arg, siehfp_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
