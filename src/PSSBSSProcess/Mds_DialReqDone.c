/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Mds {
    unsigned int open : 1;
    unsigned int pending : 1;
    unsigned int dialing : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    struct GPhoneReq req;
    char pad1c[0x5c - 0x1c];
    char param[0x98 - 0x5c];
    int err;
    char pad9c[0x1b4 - 0x9c];
    unsigned char flags[0x3d8 - 0x1b4];
    char job[0x588 - 0x3d8];
    unsigned int line;
    char pad58c[0x77c - 0x58c];
    char clcc[4];
};

int GPhoneJob_GetId(void *j) __asm__("FUN_081673e0");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534") __attribute__((pure));
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void Mds_DialReqDone(struct Mds *d, unsigned int status) __asm__("FUN_08179200");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct Mds *d, unsigned int status), struct Mds *d) __asm__("FUN_081672e4");

void Mds_DialReqDone(struct Mds *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    unsigned int timeout = 12000;

    if (GPhoneJob_GetId(d->job) == 0) {
        if (status == 1) {
            d->pending = 0;
            d->dialing = 0;
        } else {
            if (d->pending) {
                d->pending = 0;
                FUN_081a240c(d->clcc);
            }
            GPhoneSrv_Complete(d->srv, req, d->param);
        }
    } else {
        if (GPhoneFlags_TestBit(d->flags, 19) == 0) {
            if (status != 0)
                GPhoneSrv_SetLineState(d->srv, d->line, 0);
            else
                GPhoneSrv_SetLineState(d->srv, d->line, 2);
            GPhoneSrv_SyncLines(d->srv);
        }
        switch (status) {
        case 0:
            if (!d->dialing)
                d->pending = 1;
            else
                timeout = 20000;
            if (GPhoneJob_Start(d->job, 0, 500, timeout, 1000, Mds_DialReqDone, d) != 0)
                GPhoneSrv_Complete(d->srv, req, d->param);
            break;
        case 1:
            GPhoneSrv_Dispatch(d->srv, req, 3, d->err);
            break;
        case 2:
            GPhoneSrv_Dispatch(d->srv, req, 5, 0);
            break;
        default:
            GPhoneSrv_Dispatch(d->srv, req, 5, 0);
            break;
        }
        FUN_081a240c(d->clcc);
    }
    if (req->id == 0)
        d->dialing = 0;
}
