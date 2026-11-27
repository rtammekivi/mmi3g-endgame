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

struct Ecall {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct HfpMap ecall_job_handlers[] __asm__("d_083b2c05+10847");
extern const struct HfpMap ecall_req_handlers[] __asm__("d_083b2c05+10711");

int Ecall_MapLookup(int key, const struct HfpMap *m) __asm__("FUN_0819f1c0");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void Ecall_IsSupported(struct Ecall *d, struct GPhoneReq *req) __asm__("FUN_081a0498");

void Ecall_IsSupported(struct Ecall *d, struct GPhoneReq *req)
{
    if (Ecall_MapLookup(req->arg, ecall_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (Ecall_MapLookup(req->arg, ecall_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
