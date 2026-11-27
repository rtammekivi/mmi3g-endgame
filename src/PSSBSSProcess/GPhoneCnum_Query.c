/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    unsigned int code;
    void *arg;
};

struct GPhoneCnum {
    void *srv;
    void *job;
    unsigned int open : 1;
    unsigned int valid : 1;
    unsigned int : 30;
    int f0c;
    unsigned int delay;
    unsigned int timeout;
    void *ctx;
    void (*cb)(void *ctx);
};

extern char s_ATCNUM[] __asm__("s_0835ab00");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void GPhoneCnum_Done(struct GPhoneCnum *n) __asm__("FUN_081a6240");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneCnum *n), struct GPhoneCnum *n) __asm__("FUN_081672e4");

void GPhoneCnum_Query(struct GPhoneCnum *n, struct GPhoneReq *req, unsigned int delay, unsigned int timeout, void (*cb)(void *ctx), void *ctx) __asm__("FUN_081a60b8");

void GPhoneCnum_Query(struct GPhoneCnum *n, struct GPhoneReq *req, unsigned int delay, unsigned int timeout, void (*cb)(void *ctx), void *ctx)
{
    if (req->arg == 0)
        GPhoneSrv_Dispatch(n->srv, req, 4, 0);
    else if (GPhoneJob_GetState(n->job) == 0) {
        n->delay = delay;
        n->timeout = timeout;
        n->cb = cb;
        n->ctx = ctx;
        if (GPhoneJob_Start(n->job, s_ATCNUM, delay, 0, timeout, GPhoneCnum_Done, n) != 0)
            GPhoneSrv_Dispatch(n->srv, req, 5, 0);
    }
}
