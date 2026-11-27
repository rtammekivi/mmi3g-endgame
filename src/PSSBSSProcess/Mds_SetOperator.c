/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvOperIn {
    int mode;
    int code;
    char mccMnc[8];
    char longName[27];
    char shortName[9];
};

struct MdsOperName {
    int len;
    char name[4];
};

struct MdsOperArg {
    unsigned int mode;
    struct MdsOperName *oper;
};

struct GPhoneReq {
    int id;
    int code;
    struct MdsOperArg arg;
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x3d8 - 0x8];
    char job[0x20];
    char cmd[0x5ac - 0x3f8];
    struct GPhoneSrvOperIn oper;
};

extern char s_08356e9c[] __asm__("s_08356e9c");
extern char s_08356eb0[] __asm__("s_08356eb0");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_SetOperator(struct GPhoneSrv *s, struct GPhoneSrvOperIn *in) __asm__("FUN_0815c4b4");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct Mds *d, unsigned int status), struct Mds *d) __asm__("FUN_081672e4");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void Mds_OperDone(struct Mds *d, unsigned int status) __asm__("FUN_08178d38");

void Mds_SetOperator(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179ca0");

void Mds_SetOperator(struct Mds *d, struct GPhoneReq *req)
{
    struct MdsOperArg *a = &req->arg;
    int mode = 0;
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
        break;
    }
    if (a->oper == 0 && (a->mode == 1 || a->mode == 3)) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (GPhoneJob_GetState(d->job) != 0)
        return;
    if (a->mode == 1 || a->mode == 3)
        sprintf(d->cmd, s_08356e9c, mode, a->oper->name);
    else
        sprintf(d->cmd, s_08356eb0, mode);
    r = GPhoneJob_Start(d->job, d->cmd, 10, 0, 40000, Mds_OperDone, d);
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
