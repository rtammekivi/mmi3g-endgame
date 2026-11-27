/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75Buf {
    char *buf;
    unsigned int len;
};

struct GPhoneReq {
    int id;
    int code;
    struct AC75Buf arg;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0xc0 - 0x1c];
    struct AC75Buf resp;
    char pad8[0x66c - 0xc8];
    char job[0x40];
    char cmd[4];
};

extern char s_083558a4[] __asm__("s_083558a4");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct AC75 *d, unsigned int status), struct AC75 *d) __asm__("FUN_081672e4");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void AC75_SimInfoDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168bc0");

void AC75_SimCmd(struct AC75 *d, struct GPhoneReq *req, char *at) __asm__("FUN_08169f64");

void AC75_SimCmd(struct AC75 *d, struct GPhoneReq *req, char *at)
{
    struct AC75Buf *a = &req->arg;
    struct AC75Buf *r = &d->resp;

    if (a->buf == 0 || a->len == 0) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (GPhoneJob_GetState(d->job) != 0)
        return;
    StarRec_PAL_memset(req->arg.buf, 0, a->len);
    *r = req->arg;
    sprintf(d->cmd, s_083558a4, at);
    if (GPhoneJob_Start(d->job, d->cmd, 500, 0, 2000, AC75_SimInfoDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
}
