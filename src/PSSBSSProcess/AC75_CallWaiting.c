/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75Ccwa {
    unsigned int mode;
    unsigned int cls;
};

struct GPhoneReq {
    int id;
    int code;
    struct AC75Ccwa a;
};

extern const char s_ccwa[] __asm__("s_08355bb0");
extern const char s_cls[] __asm__("d_08355b85+3");
extern const char s_end[] __asm__("d_08355b92+2");

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x66c - 0x1c];
    char job[0x40];
    char cmd[4];
};


int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout,
                    void (*cb)(struct AC75 *d, unsigned int status), struct AC75 *d) __asm__("FUN_081672e4");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void AC75_ReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168b74");

void AC75_CallWaiting(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816b0c0");

void AC75_CallWaiting(struct AC75 *d, struct GPhoneReq *req)
{
    struct AC75Ccwa *a = &req->a;
    char buf[12];

    if (req->a.mode > 2 || a->cls > 0xff) {
        { register int k __asm__ ("r9"); __asm__ ("" : "=r" (k)); __asm__ ("" : "+r" (d) : "r" (k)); }
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (GPhoneJob_GetState(d->job) != 0)
        return;
    sprintf(d->cmd, s_ccwa, req->a.mode);
    if (a->cls != 0) {
        sprintf(buf, s_cls, a->cls);
        StarRec_PAL_strcat(d->cmd, buf);
    }
    StarRec_PAL_strcat(d->cmd, s_end);
    if (GPhoneJob_Start(d->job, d->cmd, 10, 0, 40000, AC75_ReqDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
}
