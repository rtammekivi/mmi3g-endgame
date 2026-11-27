/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

union GPhoneMode {
    unsigned int raw;
    struct {
        unsigned int : 3;
        unsigned int call : 1;
        unsigned int : 28;
    } b;
};

struct Mds {
    unsigned int open : 1;
    unsigned int pending : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    struct GPhoneReq req;
    char pad1c[0x5c - 0x1c];
    char param[0x98 - 0x5c];
    int err;
    char pad9c[0x3d8 - 0x9c];
    char job[0x588 - 0x3d8];
    unsigned int line;
    char pad58c[0x658 - 0x58c];
    char ind[0x77c - 0x658];
    char clcc[4];
};

int GPhoneJob_GetId(void *j) __asm__("FUN_081673e0");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
unsigned int GPhoneSrv_GetMode(struct GPhoneSrv *d) __asm__("FUN_0815b300");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void Mds_CallReqDone(struct Mds *d, unsigned int status) __asm__("FUN_08179364");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct Mds *d, unsigned int status), struct Mds *d) __asm__("FUN_081672e4");

void Mds_CallReqDone(struct Mds *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    union GPhoneMode mode;

    if (GPhoneJob_GetId(d->job) == 0) {
        if (d->pending) {
            d->pending = 0;
            FUN_081a240c(d->clcc);
        }
        GPhoneSrv_Complete(d->srv, req, d->param);
    } else {
        mode.raw = GPhoneSrv_GetMode(d->srv);
        if (status != 0 && mode.b.call) {
            GPhoneSrv_SetLineState(d->srv, d->line, 0);
            GPhoneSrv_SyncLines(d->srv);
        }
        switch (status) {
        case 0:
            if (GPhoneJob_Start(d->job, 0, 500, 12000, 1000, Mds_CallReqDone, d) != 0)
                GPhoneSrv_Complete(d->srv, req, d->param);
            else
                d->pending = 1;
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
        GPhoneInd_AtStart(d->ind);
    }
}
