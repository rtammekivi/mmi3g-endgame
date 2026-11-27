/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct PscPin {
    unsigned int type;
    char pin[4];
};

struct GPhoneReq {
    int id;
    int code;
    struct PscPin *arg;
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
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x37c - 0x1cc];
    struct PscSeq seq;
    char pad3a8[0x3ac - 0x3a8];
    char cmd[4];
};

extern const char s_cpin[] __asm__("s_08357c10");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");
void Psc_EnterPinDone(struct Psc *d, unsigned int status) __asm__("FUN_08181548");

void Psc_EnterPin(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_081834cc");

static __inline__ void Psc_SendPin(struct Psc *d, struct GPhoneReq *req, unsigned int type, char *pin)
{
    struct PscSeq *s;
    char *cmd;

    if (type <= 1) {
        s = &d->seq;
        if (s->job.state == 0) {
            cmd = d->cmd;
            StarRec_PAL_sprintf(cmd, s_cpin, pin);
            s->job.cmd = cmd;
            s->job.cb = (void (*)(void *, unsigned int))Psc_EnterPinDone;
            GPhoneTask_Add(d->tasks, &d->seq.job, 500, 0, 45000);
            GPhoneSrv_SetParam7(d->srv, 1);
        }
    } else
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
}

void Psc_EnterPin(struct Psc *d, struct GPhoneReq *req)
{
    struct PscPin *p = req->arg;

    Psc_SendPin(d, req, p->type, p->pin);
}
