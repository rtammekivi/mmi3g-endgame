/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct MotMap {
    int key;
    int val;
};

struct Mot {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct MotMap mot_job_handlers[] __asm__("d_083b2c05+0x204f");
extern const struct MotMap mot_req_handlers[] __asm__("d_083b2c05+0x1f9f");

int Mot_MapLookup(int key, const struct MotMap *m) __asm__("FUN_0819074c");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void Mot_IsSupported(struct Mot *d, struct GPhoneReq *req) __asm__("FUN_08191890");

void Mot_IsSupported(struct Mot *d, struct GPhoneReq *req)
{
    if (Mot_MapLookup(req->arg, mot_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (Mot_MapLookup(req->arg, mot_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
