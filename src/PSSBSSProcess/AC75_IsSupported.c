/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct GPhoneHandler {
    int id;
    void (*fn)(void);
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
};

extern const struct GPhoneHandler ac75_query_handlers[] __asm__("d_083a0907+73573");
extern const struct GPhoneHandler ac75_req_handlers[] __asm__("d_083a0907+73277");
extern const struct GPhoneHandler ac75_job_handlers[] __asm__("d_083a0907+73093");

int GPhoneTable_Lookup(int key, const struct GPhoneHandler *tab) __asm__("FUN_08168110");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void AC75_IsSupported(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816b82c");

void AC75_IsSupported(struct AC75 *d, struct GPhoneReq *req)
{
    if (GPhoneTable_Lookup(req->arg, ac75_query_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (GPhoneTable_Lookup(req->arg, ac75_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (GPhoneTable_Lookup(req->arg, ac75_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
