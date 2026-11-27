/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    char *arg;
};

struct PscAtJob {
    void *list;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x39c - 0x1cc];
    struct PscAtJob job;
    char pad3a8[0x3ac - 0x3a8];
    char cmd[4];
};

extern const char s_vts[] __asm__("s_08357b44");

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void Psc_ReqDone(void *d, unsigned int status) __asm__("FUN_08181794");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_SendDtmf(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_08182590");

void Psc_SendDtmf(struct Psc *d, struct GPhoneReq *req)
{
    char *dtmf = req->arg;
    unsigned int len;

    if (dtmf == 0)
        goto err;
    if (d->job.list != 0)
        return;
    len = StarRec_PAL_strlen(dtmf);
    if (len > 29) {
err:
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
    } else {
        StarRec_PAL_sprintf(d->cmd, s_vts, dtmf);
        d->job.cmd = d->cmd;
        d->job.cb = Psc_ReqDone;
        GPhoneTask_Add(d->tasks, &d->job, 500, 0, len * 1100);
    }
}
