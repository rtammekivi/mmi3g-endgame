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

struct Ecall {
    unsigned int open : 1;
    unsigned int indPending : 1;
    struct GPhoneSrv *srv;
    char pad8[0x14 - 0x8];
    struct GPhoneReq req;
    char pad20[0x60 - 0x20];
    struct GPhoneParam param;
    char pad9c[0x1b8 - 0x9c];
    unsigned char flags[0x1c8 - 0x1b8];
    int f1c8;
    char pad1cc[0x39c - 0x1cc];
    char job[0x684 - 0x39c];
    int f684;
    char pad688[0x864 - 0x688];
    char ind[4];
};

int GPhoneJob_GetId(void *j) __asm__("FUN_081673e0") __attribute__((pure));
int GPhoneInd_AtStart(void *ind) __asm__("FUN_081a240c");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534") __attribute__((pure));
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, int line, int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct Ecall *, unsigned int), struct Ecall *d) __asm__("FUN_081672e4");

void Ecall_DialReqDone(struct Ecall *d, unsigned int status) __asm__("FUN_0819f420");

void Ecall_DialReqDone(struct Ecall *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;

    if (GPhoneJob_GetId(d->job) == 0) {
        if (status == 1) {
            d->indPending = 0;
            return;
        }
        if (d->indPending) {
            d->indPending = 0;
            GPhoneInd_AtStart(d->ind);
        }
        GPhoneSrv_Complete(d->srv, req, &d->param);
        return;
    }
    if (GPhoneFlags_TestBit(d->flags, 19) == 0) {
        if (status != 0)
            GPhoneSrv_SetLineState(d->srv, d->f684, 0);
        else
            GPhoneSrv_SetLineState(d->srv, d->f684, 2);
        GPhoneSrv_SyncLines(d->srv);
    }
    switch (status) {
    case 0:
        d->indPending = 1;
        if (FUN_081672e4(d->job, 0, 500, 12000, 1000, Ecall_DialReqDone, d) != 0)
            GPhoneSrv_Complete(d->srv, req, &d->param);
        break;
    case 1:
        GPhoneSrv_Dispatch(d->srv, req, 3, d->f1c8);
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
