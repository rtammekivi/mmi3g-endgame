/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct MotHfp15Map {
    int key;
    int val;
};

struct MotHfp15 {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct MotHfp15Map mothfp15_job_handlers[] __asm__("d_083b2c05+0x224b");
extern const struct MotHfp15Map mothfp15_req_handlers[] __asm__("d_083b2c05+0x2183");

int MotHfp15_MapLookup(int key, const struct MotHfp15Map *m) __asm__("FUN_08192f98");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void MotHfp15_IsSupported(struct MotHfp15 *d, struct GPhoneReq *req) __asm__("FUN_081945ec");

void MotHfp15_IsSupported(struct MotHfp15 *d, struct GPhoneReq *req)
{
    if (MotHfp15_MapLookup(req->arg, mothfp15_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (MotHfp15_MapLookup(req->arg, mothfp15_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
