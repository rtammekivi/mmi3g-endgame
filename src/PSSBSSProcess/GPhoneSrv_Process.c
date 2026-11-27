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

struct GPhoneSrvLink {
    char pad0[0x28];
    int (*send)(void *ctx, struct GPhoneReq *req);
    void *ctx;
};

struct GPhoneSrv {
    void *phone;
    char pad4[0x8 - 0x4];
    unsigned init : 1;
    unsigned connected : 1;
    unsigned : 30;
    char padc[0x1bbc - 0xc];
    struct GPhoneSrvLink link;
    char pad1bec[0x2c44 - 0x1bec];
    struct GPhoneReq cur;
};

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int GPhone_Dispatch(void *g, struct GPhoneReq *req, int status, int arg) __asm__("FUN_08158dd4");
GPhoneSrvHandler GPhoneSrv_FindHandler(int code, struct GPhoneSrvHandlerEntry *t) __asm__("FUN_0815aac4");

extern struct GPhoneSrvHandlerEntry gphonedev_handlers[] __asm__("d_083a0907+69893");

int GPhoneSrv_Process(struct GPhoneSrv *d, struct GPhoneReq *req) __asm__("FUN_0815cd1c");

int GPhoneSrv_Process(struct GPhoneSrv *d, struct GPhoneReq *req)
{
    int ret = 0;
    GPhoneSrvHandler fn;

    if (d == 0)
        return -9999;
    if (!d->init)
        ret = -100;
    else {
        if (req->code == 4 && d->cur.id == 0) {
            memcpy(&d->cur, req, sizeof(*req));
            req->id = 0;
        }
        if (d->cur.id != 0)
            req = &d->cur;
        if (d->connected)
            d->link.send(d->link.ctx, req);
        else if (req->id != 0) {
            fn = GPhoneSrv_FindHandler(req->code, gphonedev_handlers);
            if (fn != 0)
                fn(d, req);
            else
                GPhone_Dispatch(d->phone, req, 2, 0);
        }
    }
    return ret;
}
