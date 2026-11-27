/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct GsmSiaMap {
    int key;
    int val;
};

struct GsmSia {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct GsmSiaMap gsmsia_job_handlers[] __asm__("d_083b2c05+0xb03");
extern const struct GsmSiaMap gsmsia_req_handlers[] __asm__("d_083b2c05+0xa33");

int GsmSia_MapLookup(int key, const struct GsmSiaMap *m) __asm__("FUN_0817d2f8");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void GsmSia_IsSupported(struct GsmSia *d, struct GPhoneReq *req) __asm__("FUN_0817e83c");

void GsmSia_IsSupported(struct GsmSia *d, struct GPhoneReq *req)
{
    if (GsmSia_MapLookup(req->arg, gsmsia_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (GsmSia_MapLookup(req->arg, gsmsia_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
