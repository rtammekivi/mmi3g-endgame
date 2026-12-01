/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    unsigned int code;
    union {
        char *arg;
        int i;
    } u;
};

struct GPhoneDtmf {
    void *srv;
    void *job;
    unsigned int delay;
    unsigned int timeout;
    struct GPhoneReq *req;
    int idx;
    char cmd[16];
};

extern const char s_ATVTS[] __asm__("s_0835aab4");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void GPhoneDtmf_Step(struct GPhoneDtmf *d, unsigned int res) __asm__("FUN_081a5774");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneDtmf *d, unsigned int res), struct GPhoneDtmf *d) __asm__("FUN_081672e4");

void GPhoneDtmf_Send(struct GPhoneDtmf *d, struct GPhoneReq *req) __asm__("FUN_081a56c0");

void GPhoneDtmf_Send(struct GPhoneDtmf *d, struct GPhoneReq *req)
{
    char c;
    int z = 0;
    __asm__ ("" : "+r"(z));
    if (req->u.arg != 0) {
        if (GPhoneJob_GetState(d->job) != 0)
            return;
        d->idx = z;
        c = req->u.arg[0];
        d->idx = 1;
        if (c != 0)
            goto send;
    }
    GPhoneSrv_Dispatch(d->srv, req, 4, 0);
    return;
send:
    sprintf(d->cmd, s_ATVTS, c);
    if (GPhoneJob_Start(d->job, d->cmd, d->delay, 0, d->timeout, GPhoneDtmf_Step, d) != 0) {
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        return;
    }
    if (d->req != 0)
        GPhoneSrv_Dispatch(d->srv, d->req, 5, 0);
    d->req = req;
}

