/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct Hfp15Map {
    int key;
    int val;
};

struct Hfp15 {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct Hfp15Map hfp15_job_handlers[] __asm__("d_083b2c05+0x1c27");
extern const struct Hfp15Map hfp15_req_handlers[] __asm__("d_083b2c05+0x1b37");

int Hfp15_MapLookup(int key, const struct Hfp15Map *m) __asm__("FUN_0818b404");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void Hfp15_IsSupported(struct Hfp15 *d, struct GPhoneReq *req) __asm__("FUN_0818c57c");

void Hfp15_IsSupported(struct Hfp15 *d, struct GPhoneReq *req)
{
    if (Hfp15_MapLookup(req->arg, hfp15_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (Hfp15_MapLookup(req->arg, hfp15_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
