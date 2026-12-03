/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-strict-aliasing */
struct GPhoneSrv;

struct AC75SrsaArg {
    int a;
    int b;
    int c;
    int d;
    int e;
};

struct GPhoneReq {
    int id;
    int code;
    struct AC75SrsaArg arg;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0xfc - 0x1c];
    int callParam;
    char pad100[0x68c - 0x100];
    char job[0x8d2 - 0x68c];
    char cmd[4];
};

extern char s_08355b40[] __asm__("s_08355b40");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct AC75 *d, unsigned int status), struct AC75 *d) __asm__("FUN_081672e4");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void AC75_CallReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168cd0");

void AC75_SetAudioParam(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816ac18");

void AC75_SetAudioParam(struct AC75 *d, struct GPhoneReq *req)
{
    int *p = &d->callParam;
    int a = req->arg.a;
    int b = req->arg.b;
    int c = req->arg.c;
    int dd = req->arg.d;
    int e = req->arg.e;
    void *job = d->job;

    if (GPhoneJob_GetState(job) == 0) {
        *p = 8;
        sprintf(d->cmd, s_08355b40, a, b, c, dd, e);
        if (GPhoneJob_Start(job, d->cmd, 500, 0, 15000, AC75_CallReqDone, d) != 0)
            GPhoneSrv_Dispatch(d->srv, req, 5, 0);
    }
}
