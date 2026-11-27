/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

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

struct MotHfp15 {
    unsigned int open : 1;
    unsigned int indPending : 1;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad18[0x58 - 0x18];
    struct GPhoneParam param;
    int f94;
    int f98;
    int f9c;
    char padA0[0x24c - 0xa0];
    char job[0x330 - 0x24c];
    unsigned int line;
    char pad334[0x450 - 0x334];
    char ind[0x574 - 0x450];
    char clcc[4];
};

int GPhoneJob_GetId(void *j) __asm__("FUN_081673e0");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
unsigned int GPhoneSrv_GetMode(struct GPhoneSrv *d) __asm__("FUN_0815b300");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneJob_Start(void *t, char *cmd, unsigned int a, unsigned int b, unsigned int c, void (*cb)(struct MotHfp15 *, unsigned int), struct MotHfp15 *d) __asm__("FUN_081672e4");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int FUN_081a2424(void *t, int delay) __asm__("FUN_081a2424");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void MotHfp15_CallReqDone(struct MotHfp15 *d, unsigned int status) __asm__("FUN_08193af4");

void MotHfp15_CallReqDone(struct MotHfp15 *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    union GPhoneMode mode;

    if (GPhoneJob_GetId(d->job) == 0) {
        if (d->indPending) {
            d->indPending = 0;
            FUN_081a240c(d->clcc);
        }
        GPhoneSrv_Complete(d->srv, req, &d->param);
        return;
    }
    mode.raw = GPhoneSrv_GetMode(d->srv);
    if (status != 0 && mode.b.call) {
        GPhoneSrv_SetLineState(d->srv, d->line, 0);
        GPhoneSrv_SyncLines(d->srv);
    }
    switch (status) {
    case 0:
        if (GPhoneJob_Start(d->job, 0, 500, 12000, 1000, MotHfp15_CallReqDone, d) != 0)
            GPhoneSrv_Complete(d->srv, req, &d->param);
        else
            d->indPending = 1;
        break;
    case 1:
        GPhoneSrv_Dispatch(d->srv, req, 3, d->f9c);
        break;
    case 2:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    default:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    }
    if (d->req.code == 34 || d->req.code == 30)
        FUN_081a2424(d->clcc, 1500);
    else
        FUN_081a240c(d->clcc);
    GPhoneInd_AtStart(d->ind);
}
