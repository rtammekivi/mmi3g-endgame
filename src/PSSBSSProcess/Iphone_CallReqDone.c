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

struct Iphone {
    unsigned int open : 1;
    unsigned int indPending : 1;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad18[0x58 - 0x18];
    struct GPhoneParam param;
    char pad94[0x248 - 0x94];
    char job[0x3d4 - 0x248];
    char ind[4];
};

int GPhoneJob_GetId(void *j) __asm__("FUN_081673e0");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct Iphone *, unsigned int), struct Iphone *d) __asm__("FUN_081672e4");

void Iphone_CallReqDone(struct Iphone *d, unsigned int status) __asm__("FUN_0819a244");

void Iphone_CallReqDone(struct Iphone *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;

    if (GPhoneJob_GetId(d->job) == 0) {
        if (d->indPending) {
            d->indPending = 0;
            GPhoneInd_AtStart(d->ind);
        }
        GPhoneSrv_Complete(d->srv, req, &d->param);
        return;
    }
    switch (status) {
    case 0:
        if (FUN_081672e4(d->job, 0, 500, 5000, 1000, Iphone_CallReqDone, d) != 0)
            GPhoneSrv_Complete(d->srv, req, &d->param);
        else
            d->indPending = 1;
        break;
    case 1:
        GPhoneSrv_Dispatch(d->srv, req, 3, 0);
        break;
    case 2:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    default:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    }
    GPhoneInd_AtStart(d->ind);
}
