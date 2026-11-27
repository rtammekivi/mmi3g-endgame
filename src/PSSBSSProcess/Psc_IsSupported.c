/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct PscMap {
    int key;
    int val;
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct PscMap psc_job_handlers[] __asm__("d_083b2c05+0xef3");
extern const struct PscMap psc_req_handlers[] __asm__("d_083b2c05+0xdeb");

int Psc_MapLookup(int key, const struct PscMap *m) __asm__("FUN_08180768");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void Psc_IsSupported(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_08183894");

void Psc_IsSupported(struct Psc *d, struct GPhoneReq *req)
{
    if (Psc_MapLookup(req->arg, psc_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (Psc_MapLookup(req->arg, psc_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
