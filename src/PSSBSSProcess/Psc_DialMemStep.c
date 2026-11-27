/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    char *number;
};

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

struct PscAtJob {
    void *list;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct PscSeq {
    char pad0[0x14];
    unsigned int step;
    char pad18[0x20 - 0x18];
    struct PscAtJob job;
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad18[0x1cc - 0x18];
    char tasks[0x37c - 0x1cc];
    struct PscSeq seq;
    char pad3a8[0x3ac - 0x3a8];
    char cmd[0x484 - 0x3ac];
    unsigned int line;
    char pad488[0x4cc - 0x488];
    char job4cc[4];
};

extern const char s_atd[] __asm__("s_08357940");

int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");
int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");

void Psc_DialMemStep(struct Psc *d, unsigned int status) __asm__("FUN_08180dcc");

void Psc_DialMemStep(struct Psc *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    char *number = req->number;
    struct GPhoneParam p;
    struct PscSeq *s;

    switch (status) {
    case 0:
        s = &d->seq;
        switch (s->step) {
        case 0:
            s->step = 1;
            StarRec_PAL_sprintf(d->cmd, s_atd, number);
            s->job.cmd = d->cmd;
            s->job.cb = (void (*)(void *, unsigned int))Psc_DialMemStep;
            GPhoneTask_Add(d->tasks, &d->seq.job, 500, 0, 3000);
            break;
        case 1:
            s->step = 0;
            p.type = d->line;
            GPhoneSrv_Complete(d->srv, req, &p);
            break;
        default:
            GPhoneSrv_Dispatch(d->srv, req, 5, 0);
            break;
        }
        break;
    case 1:
        GPhoneSrv_Dispatch(d->srv, req, 3, 0);
        break;
    case 2:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    default:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    }
    GPhoneTask_Trigger(d->tasks, d->job4cc);
}
