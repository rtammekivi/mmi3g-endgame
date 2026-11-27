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

struct N6310 {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct HfpMap n6310_job_handlers[] __asm__("d_083b2c05+0x5a3");
extern const struct HfpMap n6310_req_handlers[] __asm__("d_083b2c05+0x513");

int N6310_MapLookup(int key, const struct HfpMap *m) __asm__("FUN_08176528");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void N6310_IsSupported(struct N6310 *h, struct GPhoneReq *req) __asm__("FUN_081775b0");

void N6310_IsSupported(struct N6310 *h, struct GPhoneReq *req)
{
    if (N6310_MapLookup(req->arg, n6310_job_handlers) != 0)
        GPhoneSrv_Complete(h->srv, req, 0);
    else if (N6310_MapLookup(req->arg, n6310_req_handlers) != 0)
        GPhoneSrv_Complete(h->srv, req, 0);
    else
        GPhoneSrv_Dispatch(h->srv, req, 2, 0);
}
