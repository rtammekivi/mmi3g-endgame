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

struct Mot {
    unsigned int open : 1;
    unsigned int indPending : 1;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad18[0x58 - 0x18];
    struct GPhoneParam param;
    char pad94[0x98 - 0x94];
    int f98;
    char pad9c[0x248 - 0x9c];
    char job[0x4b4 - 0x248];
    char clcc[4];
};

int GPhoneJob_GetId(void *j) __asm__("FUN_081673e0");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct Mot *, unsigned int), struct Mot *d) __asm__("FUN_081672e4");

void Mot_CallReqDone(struct Mot *d, unsigned int status) __asm__("FUN_08190e9c");

void Mot_CallReqDone(struct Mot *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;

    if (GPhoneJob_GetId(d->job) == 0) {
        if (d->indPending) {
            d->indPending = 0;
            FUN_081a240c(d->clcc);
        }
        GPhoneSrv_Complete(d->srv, req, &d->param);
        return;
    }
    switch (status) {
    case 0:
        if (FUN_081672e4(d->job, 0, 500, 12000, 1000, Mot_CallReqDone, d) != 0)
            GPhoneSrv_Complete(d->srv, req, &d->param);
        else
            d->indPending = 1;
        break;
    case 1:
        GPhoneSrv_Dispatch(d->srv, req, 3, d->f98);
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
