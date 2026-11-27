/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneParam {
    int type;
    int val;
    char data[52];
};

struct GPhoneCtx {
    int a;
    int b;
};

struct GPhoneReq {
    int id;
    int code;
    struct GPhoneParam param;
    struct GPhoneCtx ctx;
};

struct GPhoneSrv;

typedef void (*GPhoneSrvHandler)(struct GPhoneSrv *d, struct GPhoneReq *req);

struct GPhoneSrvHandlerEntry {
    int code;
    GPhoneSrvHandler fn;
};

struct GPhoneSrv {
    void *phone;
    char pad4[0x2c44 - 0x4];
    struct GPhoneReq cur;
};

int GPhone_Dispatch(void *g, struct GPhoneReq *req, int status, int arg) __asm__("FUN_08158dd4");
int GPhone_Complete(void *g, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_08158e34");
GPhoneSrvHandler GPhoneSrv_FindHandler(int code, struct GPhoneSrvHandlerEntry *t) __asm__("FUN_0815aac4");

extern struct GPhoneSrvHandlerEntry gphonedev_handlers[] __asm__("d_083a0907+69893");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg)
{
    GPhoneSrvHandler fn;

    if (d == 0)
        return -9999;
    if (d->cur.id != 0 && d->cur.param.type == req->id) {
        GPhone_Dispatch(d->phone, req, 1, 0);
        GPhone_Complete(d->phone, &d->cur, 0);
        return 0;
    }
    if (status == 2) {
        fn = GPhoneSrv_FindHandler(req->code, gphonedev_handlers);
        if (fn != 0) {
            fn(d, req);
            return 0;
        }
        GPhone_Dispatch(d->phone, req, 2, 0);
    } else
        GPhone_Dispatch(d->phone, req, status, arg);
    return 0;
}

int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p)
{
    if (d == 0)
        return -9999;
    if (d->cur.id != 0 && d->cur.param.type == req->id) {
        GPhone_Complete(d->phone, req, p);
        GPhone_Dispatch(d->phone, &d->cur, 4, 0);
        return 0;
    }
    GPhone_Complete(d->phone, req, p);
    return 0;
}
