/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    unsigned int code;
    char *arg;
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
int GPhoneSrv_Complete(void *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void GPhoneDtmf_Step(struct GPhoneDtmf *d, unsigned int res) __asm__("FUN_081a5774");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneDtmf *d, unsigned int res), struct GPhoneDtmf *d) __asm__("FUN_081672e4");


void GPhoneDtmf_Step(struct GPhoneDtmf *dd, unsigned int res)
{
    struct GPhoneDtmf *d = dd;
    char c;
    switch (res) {
    case 0:
        c = d->req->arg[d->idx++];
        if (c == 0)
            GPhoneSrv_Complete(d->srv, d->req, 0);
        else {
            sprintf(d->cmd, s_ATVTS, c);
            if (GPhoneJob_Start(d->job, d->cmd, d->delay, 0, d->timeout, GPhoneDtmf_Step, d) != 0)
                GPhoneSrv_Dispatch(d->srv, d->req, 5, 0);
        }
        break;
    case 1:
        GPhoneSrv_Dispatch(d->srv, d->req, 3, 0);
        break;
    case 2:
        GPhoneSrv_Dispatch(d->srv, d->req, 5, 0);
        break;
    default:
        GPhoneSrv_Dispatch(d->srv, d->req, 5, 0);
        break;
    }
    if (d->req->id == 0)
        d->req = 0;
}
