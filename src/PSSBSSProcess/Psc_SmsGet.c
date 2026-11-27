/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSmsArgs {
    unsigned int index;
    unsigned int storage;
    void *buf;
};

struct GPhoneReq {
    int id;
    int code;
    struct GPhoneSmsArgs sms;
};

struct PscAtJob {
    void *list;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int : 25;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x39c - 0x1cc];
    struct PscAtJob job;
    char pad3a8[0x3ac - 0x3a8];
    char cmd[0x10c3 - 0x3ac];
    unsigned char features;
    char pad10c4[0x1108 - 0x10c4];
    unsigned int storage;
};

extern const char s_pmgr[] __asm__("s_08357bd4");
extern const char s_cmgr[] __asm__("s_08357be0");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

int Psc_SmsSelectStorage(struct Psc *d, void (*cb)(void *d, unsigned int status), unsigned int storage, int a) __asm__("FUN_081818b8");
void Psc_SmsStepDone(void *d, unsigned int status) __asm__("FUN_08181868");
int Psc_SmsQueryStorage(struct Psc *d, void (*cb)(void *d, unsigned int status)) __asm__("FUN_081819dc");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void Psc_SmsReqDone(void *d, unsigned int status) __asm__("FUN_08180f2c");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_SmsGet(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_08182de4");

void Psc_SmsGet(struct Psc *d, struct GPhoneReq *req)
{
    struct GPhoneSmsArgs *a = &req->sms;

    if (d->job.list == 0) {
        if (d->b5) {
            StarRec_PAL_memset(a->buf, 0, 0x128);
            d->b5 = 0;
            d->b1 = 0;
        } else if (d->b1) {
            GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        } else if (d->b3) {
            d->b2 = 0;
            d->b3 = 0;
        } else if (d->storage != a->storage && d->b2) {
            if (Psc_SmsSelectStorage(d, Psc_SmsStepDone, a->storage, 0) != 0)
                GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        } else if (d->b2 == 0) {
            d->b6 = 0;
            if (Psc_SmsQueryStorage(d, Psc_SmsStepDone) != 0)
                GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        } else {
            if (d->features & 1)
                StarRec_PAL_sprintf(d->cmd, s_pmgr, a->index);
            else
                StarRec_PAL_sprintf(d->cmd, s_cmgr, a->index);
            d->job.cmd = d->cmd;
            d->job.cb = Psc_SmsReqDone;
            GPhoneTask_Add(d->tasks, &d->job, 10, 0, 5000);
        }
    }
    if (req->id == 0)
        d->b5 = 1;
}
