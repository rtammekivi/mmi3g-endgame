/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct MdsMap {
    int key;
    int val;
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct MdsMap mds_job_handlers[] __asm__("d_083b2c05+0x83b");
extern const struct MdsMap mds_req_handlers[] __asm__("d_083b2c05+0x6d3");

int Mds_MapLookup(int key, const struct MdsMap *m) __asm__("FUN_08178820");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void Mds_IsSupported(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_0817a708");

void Mds_IsSupported(struct Mds *d, struct GPhoneReq *req)
{
    if (Mds_MapLookup(req->arg, mds_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (Mds_MapLookup(req->arg, mds_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
