/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    unsigned int code;
    unsigned int storage;
};

struct GPhonePb {
    unsigned int open : 1;
    unsigned int failed : 1;
    unsigned int busy : 1;
    unsigned int : 2;
    unsigned int read : 1;
    unsigned int : 1;
    unsigned int listed : 1;
    unsigned int : 24;
    void (*cb)(void *ctx);
    void *cbctx;
    void *ctx;
    void *srv;
    char job[0x34 - 0x14];
    int timeout;
    int retry;
    void *arg;
    int f40;
    char pad44[0x48 - 0x44];
    char cmd[0x108 - 0x48];
    int storage;
    char pad10c[0x124 - 0x10c];
    struct GPhoneReq *req;
    char list[0x164 - 0x128];
};

int GPhoneSrv_GetSignal(void *s) __asm__("FUN_0815b3de");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhonePb_CpbsSet(struct GPhonePb *p, void *cb, unsigned int storage) __asm__("FUN_081a41ac");
int GPhonePb_CpbsRead(struct GPhonePb *p, void *cb) __asm__("FUN_081a4264");
int GPhonePb_Spbd(struct GPhonePb *p, void *cb, const char *cmd, unsigned int storage) __asm__("FUN_081a4b64");
void GPhonePb_CpbsSetDone(struct GPhonePb *p, unsigned int res) __asm__("FUN_081a50ac");
void GPhonePb_Notify(struct GPhonePb *p) __asm__("FUN_081a4ed0");
void GPhonePb_SelectDone(struct GPhonePb *p, unsigned int res) __asm__("FUN_081a4ee4");

void GPhonePb_SetStorage(struct GPhonePb *p, struct GPhoneReq *req, void (*cb)(void *ctx), void *ctx, const char *cmd) __asm__("FUN_081a4c38");

void GPhonePb_SetStorage(struct GPhonePb *p, struct GPhoneReq *req, void (*cb)(void *ctx), void *ctx, const char *cmd)
{
    unsigned int *storage = &req->storage;
    int s;
    p->cbctx = ctx;
    p->cb = cb;
    s = GPhoneSrv_GetSignal(p->srv);
    if (req->storage > 11)
        GPhoneSrv_Dispatch(p->srv, req, 4, 0);
    else if (s != 3 && s != 5)
        GPhoneSrv_Dispatch(p->srv, req, 3, 0);
    else if (GPhoneJob_GetState(p->job) == 0) {
        if (p->req == 0) {
            p->req = req;
            p->busy = 0;
            p->listed = 0;
        } else if (p->busy)
            GPhoneSrv_Dispatch(p->srv, req, 5, 0);
        else if (req->storage == 2 && p->storage != 2 && p->read && p->listed)
            GPhoneSrv_Dispatch(p->srv, req, 3, 0);
        else if (*storage == 2 && ((p->storage != 2 && p->read) || p->failed)) {
            if (GPhonePb_CpbsSet(p, GPhonePb_CpbsSetDone, *storage) != 0)
                GPhoneSrv_Dispatch(p->srv, req, 4, 0);
            else
                p->listed = !p->listed;
        } else if (*storage == 2 && !p->read) {
            if (GPhonePb_CpbsRead(p, GPhonePb_CpbsSetDone) != 0)
                GPhoneSrv_Dispatch(p->srv, req, 5, 0);
        } else if (cb != 0) {
            if (GPhonePb_Spbd(p, GPhonePb_Notify, cmd, *storage) != 0)
                GPhoneSrv_Dispatch(p->srv, req, 4, 0);
        } else if (GPhonePb_Spbd(p, GPhonePb_SelectDone, cmd, *storage) != 0)
            GPhoneSrv_Dispatch(p->srv, req, 4, 0);
    }
    if (req->id == 0)
        p->req = 0;
}
