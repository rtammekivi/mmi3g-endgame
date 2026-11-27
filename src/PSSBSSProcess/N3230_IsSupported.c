/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct N3230Map {
    int key;
    int val;
};

struct N3230 {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct N3230Map n3230_job_handlers[] __asm__("d_083b2c05+0x3e7");
extern const struct N3230Map n3230_req_handlers[] __asm__("d_083b2c05+0x33f");

int N3230_MapLookup(int key, const struct N3230Map *m) __asm__("FUN_08174078");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void N3230_IsSupported(struct N3230 *d, struct GPhoneReq *req) __asm__("FUN_08175060");

void N3230_IsSupported(struct N3230 *d, struct GPhoneReq *req)
{
    if (N3230_MapLookup(req->arg, n3230_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (N3230_MapLookup(req->arg, n3230_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
