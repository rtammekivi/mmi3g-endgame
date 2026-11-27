/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct AppleIphoneMap {
    int key;
    int val;
};

struct AppleIphone {
    void *phone;
    struct GPhoneSrv *srv;
};

extern const struct AppleIphoneMap appleiphone_job_handlers[] __asm__("d_083b2c05+0x2857");
extern const struct AppleIphoneMap appleiphone_req_handlers[] __asm__("d_083b2c05+0x278f");

int AppleIphone_MapLookup(int key, const struct AppleIphoneMap *m) __asm__("FUN_0819c250");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void AppleIphone_IsSupported(struct AppleIphone *d, struct GPhoneReq *req) __asm__("FUN_0819d47c");

void AppleIphone_IsSupported(struct AppleIphone *d, struct GPhoneReq *req)
{
    if (AppleIphone_MapLookup(req->arg, appleiphone_job_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else if (AppleIphone_MapLookup(req->arg, appleiphone_req_handlers) != 0)
        GPhoneSrv_Complete(d->srv, req, 0);
    else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
