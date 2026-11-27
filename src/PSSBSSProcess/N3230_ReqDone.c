/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

union GPhoneMode {
    unsigned int raw;
    struct {
        unsigned int : 3;
        unsigned int call : 1;
        unsigned int : 28;
    } b;
};

struct N3230 {
    unsigned int open : 1;
    unsigned int pending : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad18[0x58 - 0x18];
    struct GPhoneParam param;
    char pad94[0x244 - 0x94];
    char job[0x2c8 - 0x244];
    unsigned int line;
    char pad2cc[0x2d4 - 0x2cc];
    int err;
    char pad2d8[0x4b4 - 0x2d8];
    char clcc[4];
};

int GPhoneJob_GetId(void *j) __asm__("FUN_081673e0");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
unsigned int GPhoneSrv_GetMode(struct GPhoneSrv *d) __asm__("FUN_0815b300");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void N3230_ReqDone(struct N3230 *h, unsigned int status) __asm__("FUN_08174670");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct N3230 *h, unsigned int status), struct N3230 *h) __asm__("FUN_081672e4");

void N3230_ReqDone(struct N3230 *h, unsigned int status)
{
    struct GPhoneReq *req = &h->req;
    union GPhoneMode mode;

    if (GPhoneJob_GetId(h->job) == 0) {
        if (h->pending) {
            h->pending = 0;
            FUN_081a240c(h->clcc);
        }
        GPhoneSrv_Complete(h->srv, req, &h->param);
    } else {
        mode.raw = GPhoneSrv_GetMode(h->srv);
        if (status != 0 && mode.b.call) {
            GPhoneSrv_SetLineState(h->srv, h->line, 0);
            GPhoneSrv_SyncLines(h->srv);
        }
        switch (status) {
        case 0:
            if (GPhoneJob_Start(h->job, 0, 500, 12000, 1000, N3230_ReqDone, h) != 0)
                GPhoneSrv_Complete(h->srv, req, &h->param);
            else
                h->pending = 1;
            break;
        case 1:
            GPhoneSrv_Dispatch(h->srv, req, 3, h->err);
            break;
        case 2:
            GPhoneSrv_Dispatch(h->srv, req, 5, 0);
            break;
        default:
            GPhoneSrv_Dispatch(h->srv, req, 5, 0);
            break;
        }
        FUN_081a240c(h->clcc);
    }
}
