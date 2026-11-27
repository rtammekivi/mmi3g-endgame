/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct EcallBuf {
    char *buf;
    unsigned int len;
};

struct GPhoneReq {
    int id;
    int code;
    struct EcallBuf arg;
};

struct Ecall {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x60 - 0x8];
    struct EcallBuf resp;
    char pad68[0x39c - 0x68];
    char job[0x3bc - 0x39c];
    char cmd[4];
};

extern char s_0835a100[] __asm__("s_0835a100");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct Ecall *d, unsigned int status), struct Ecall *d) __asm__("FUN_081672e4");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void Ecall_SimInfoDone(struct Ecall *d, unsigned int status) __asm__("FUN_0819f5b0");

void Ecall_SimCmd(struct Ecall *d, struct GPhoneReq *req, char *at) __asm__("FUN_0819fff8");

void Ecall_SimCmd(struct Ecall *d, struct GPhoneReq *req, char *at)
{
    struct EcallBuf *a = &req->arg;
    struct EcallBuf *r = &d->resp;

    if (a->buf == 0 || a->len == 0) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (GPhoneJob_GetState(d->job) != 0)
        return;
    StarRec_PAL_memset(req->arg.buf, 0, a->len);
    *r = req->arg;
    sprintf(d->cmd, s_0835a100, at);
    if (GPhoneJob_Start(d->job, d->cmd, 500, 0, 2000, Ecall_SimInfoDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
}
