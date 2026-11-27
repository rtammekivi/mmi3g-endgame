/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75Clir {
    unsigned int op;
    unsigned int mode;
};

struct GPhoneReq {
    int id;
    int code;
    struct AC75Clir a;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x66c - 0x1c];
    char job[0x40];
    char cmd[4];
};

extern char s_08355bc0[] __asm__("s_08355bc0");
extern char s_08355bcc[] __asm__("s_08355bcc");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct AC75 *d, unsigned int status), struct AC75 *d) __asm__("FUN_081672e4");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void AC75_ReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168b74");

void AC75_Clir(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816b19c");

void AC75_Clir(struct AC75 *d, struct GPhoneReq *req)
{
    struct AC75Clir *a = &req->a;

    if (req->a.op - 1 > 1 || (req->a.op == 1 && a->mode > 2)) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (GPhoneJob_GetState(d->job) != 0)
        return;
    if (a->op == 1)
        sprintf(d->cmd, s_08355bc0, a->mode);
    else
        sprintf(d->cmd, s_08355bcc);
    if (GPhoneJob_Start(d->job, d->cmd, 10, 0, 40000, AC75_ReqDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
}
