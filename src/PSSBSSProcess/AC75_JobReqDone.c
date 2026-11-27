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

struct AC75 {
    unsigned int f0 : 1;
    unsigned int pendingJob : 1;
    unsigned int : 30;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
    char pad1c[0x28 - 0x1c];
    struct GPhoneReq req;
    char pad34[0xc0 - 0x34];
    struct GPhoneParam param;
    char padfc[0x274 - 0xfc];
    int err;
    char pad278[0x66c - 0x278];
    char job[0xebc - 0x66c];
    char slcc[4];
};

int GPhoneJob_GetId(void *j) __asm__("FUN_081673e0");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *, unsigned int), struct AC75 *d) __asm__("FUN_081672e4");
void FUN_081a2424(void *t, int delay) __asm__("FUN_081a2424");

void AC75_JobReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_0816947c");

void AC75_JobReqDone(struct AC75 *d, unsigned int status)
{
    void *job = d->job;
    struct GPhoneReq *req = &d->req;

    if (GPhoneJob_GetId(job) == 0) {
        if (d->pendingJob) {
            d->pendingJob = 0;
            FUN_081a240c(d->slcc);
        }
        GPhoneSrv_Complete(d->srv, req, &d->param);
    } else {
        switch (status) {
        case 0:
            if (FUN_081672e4(job, 0, 500, 12000, 1000, AC75_JobReqDone, d) != 0)
                GPhoneSrv_Complete(d->srv, req, &d->param);
            else
                d->pendingJob = 1;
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
        FUN_081a2424(d->slcc, 500);
    }
}
