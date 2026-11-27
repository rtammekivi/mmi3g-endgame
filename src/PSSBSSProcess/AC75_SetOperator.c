/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvOperIn {
    int mode;
    int code;
    char mccMnc[8];
    char longName[27];
    char shortName[9];
};

struct AC75OperName {
    int len;
    char name[4];
};

struct AC75OperArg {
    unsigned int mode;
    struct AC75OperName *oper;
};

struct GPhoneReq {
    int id;
    int code;
    struct AC75OperArg arg;
};

struct AC75 {
    unsigned int f0 : 3;
    unsigned int pendingReq : 1;
    unsigned int : 28;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
    char pad1c[0x66c - 0x1c];
    char job[0x40];
    char cmd[0xc8c - 0x6ac];
    struct GPhoneSrvOperIn oper;
};

extern char s_0835585c[] __asm__("s_0835585c");
extern char s_08355870[] __asm__("s_08355870");

int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_SetOperator(struct GPhoneSrv *s, struct GPhoneSrvOperIn *in) __asm__("FUN_0815c4b4");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct AC75 *d, unsigned int status), struct AC75 *d) __asm__("FUN_081672e4");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void AC75_OperDone(struct AC75 *d, unsigned int status) __asm__("FUN_081690b8");

void AC75_SetOperator(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_08169c24");

void AC75_SetOperator(struct AC75 *d, struct GPhoneReq *req)
{
    struct AC75OperArg *a = &req->arg;
    int mode;
    int r;

    switch (a->mode) {
    case 0:
        mode = 0;
        break;
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    case 3:
        mode = 4;
        break;
    default:
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (a->oper == 0 && (a->mode == 1 || a->mode == 3)) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (GPhoneSrv_GetState(d->srv) != 2) {
        GPhoneSrv_Dispatch(d->srv, req, 3, 0);
        return;
    }
    if (GPhoneJob_GetState(d->job) != 0 || d->pendingReq)
        return;
    if (a->mode == 1 || a->mode == 3)
        sprintf(d->cmd, s_0835585c, mode, a->oper->name);
    else
        sprintf(d->cmd, s_08355870, mode);
    r = GPhoneJob_Start(d->job, d->cmd, 10, 0, 120000, AC75_OperDone, d);
    if (r != 0) {
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        return;
    }
    if ((d->oper.code = a->mode) != 0) {
        d->oper.mccMnc[0] = r;
        d->oper.longName[0] = r;
        d->oper.shortName[0] = r;
        GPhoneSrv_SetOperator(d->srv, &d->oper);
    }
}
