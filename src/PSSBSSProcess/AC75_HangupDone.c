/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneUssd {
    int mode;
    char text[0x2dc];
    int dcs;
};

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct AC75 {
    unsigned int open : 1;
    unsigned int pending : 1;
    unsigned int dialing : 1;
    unsigned int : 29;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
    char pad1c[0x28 - 0x1c];
    struct GPhoneReq req;
    char pad34[0xc0 - 0x34];
    char param[0x250 - 0xc0];
    unsigned char flags[0x274 - 0x250];
    int err;
    char pad278[0x66c - 0x278];
    char job[0xb98 - 0x66c];
    unsigned int line;
    char padb9c[0xebc - 0xb9c];
    char clcc[4];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");
int GPhoneJob_GetId(void *j) __asm__("FUN_081673e0");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534") __attribute__((pure));
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void AC75_HangupDone(struct AC75 *d, unsigned int status) __asm__("FUN_0816892c");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct AC75 *d, unsigned int status), struct AC75 *d) __asm__("FUN_081672e4");

void AC75_HangupDone(struct AC75 *d, unsigned int status)
{
    struct GPhoneUssd u;
    struct GPhoneUssd *pu;
    struct GPhoneReq *req = &d->req;
    unsigned int timeout = 12000;

    if (GPhoneJob_GetId(d->job) == 0) {
        if (status == 1) {
            d->pending = 0;
            d->dialing = 0;
        } else {
            if (d->dialing) {
                memset(&u, 0, sizeof u);
                u.mode = 5;
                pu = &u;
                GPhoneSrv_SendData(d->srv, 9, &pu, sizeof u);
            }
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
            if (GPhoneJob_Start(d->job, 0, 500, timeout, 1000, AC75_HangupDone, d) != 0)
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
