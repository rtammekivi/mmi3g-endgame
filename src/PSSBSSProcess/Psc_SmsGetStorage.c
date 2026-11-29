/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct PscSmsArg {
    int index;
    unsigned int storage;
    void *buf;
    int count;
};

struct GPhoneReq {
    int id;
    int code;
    struct PscSmsArg arg;
};

struct PscFlags {
    unsigned int b0 : 1;
    unsigned int busy : 1;
    unsigned int cpms : 1;
    unsigned int fail : 1;
    unsigned int b4 : 1;
    unsigned int reset : 1;
    unsigned int b6 : 1;
};

struct PscAtJob {
    int state;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct PscSeq {
    char pad0[0x20];
    struct PscAtJob job;
};

struct Psc {
    struct PscFlags flags;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x37c - 0x1cc];
    struct PscSeq seq;
    char pad3a8[0x3ac - 0x3a8];
    char cmd[0x1108 - 0x3ac];
    unsigned int storage;
};

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void Psc_SmsReqDone(struct Psc *d, unsigned int status) __asm__("FUN_08180f2c");
void Psc_SmsStepDone(struct Psc *d, unsigned int status) __asm__("FUN_08181868");
int Psc_SmsSelectStorage(struct Psc *d, void (*cb)(struct Psc *, unsigned int), unsigned int storage, int mode) __asm__("FUN_081818b8");
int Psc_SmsQueryStorage(struct Psc *d, void (*cb)(struct Psc *, unsigned int)) __asm__("FUN_081819dc");

void Psc_SmsGetStorage(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_081833f0");

void Psc_SmsGetStorage(struct Psc *d, struct GPhoneReq *req)
{
    if (d->seq.job.state == 0) {
        if (d->flags.reset) {
            d->flags.busy = 0;
            d->flags.reset = 0;
        } else if (d->flags.busy) {
            GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        } else if (d->flags.fail) {
            d->flags.cpms = 0;
            d->flags.fail = 0;
        } else if (d->storage != req->arg.index && d->flags.cpms) {
            if (Psc_SmsSelectStorage(d, Psc_SmsStepDone, req->arg.index, 0) != 0)
                GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        } else if (!d->flags.cpms) {
            d->flags.b6 = 0;
            if (Psc_SmsQueryStorage(d, Psc_SmsStepDone) != 0)
                GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        } else {
            d->flags.b6 = 1;
            if (Psc_SmsQueryStorage(d, (void (*)(struct Psc *, unsigned int))Psc_SmsReqDone) != 0)
                GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        }
    }
    if (req->id == 0)
        d->flags.reset = 1;
}
