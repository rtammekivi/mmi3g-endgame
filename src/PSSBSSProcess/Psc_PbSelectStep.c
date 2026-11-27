/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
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
    char pad18[0x58 - 0x18];
    char param[0x1cc - 0x58];
    char tasks[0x37c - 0x1cc];
    struct PscSeq seq;
    char pad3a8[0x3ac - 0x3a8];
    char cmd[4];
};

extern const char s_cpbs[] __asm__("s_08357948");
extern const char s_cpbr_test[] __asm__("s_08357954");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_PbSelectStep(struct Psc *d, unsigned int status) __asm__("FUN_081811fc");

void Psc_PbSelectStep(struct Psc *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    void *param = d->param;
    struct PscSeq *s;
    char *cmd;

    switch (status) {
    case 0:
        s = &d->seq;
        switch (s->step) {
        case 0:
            s->step = 1;
            cmd = d->cmd;
            StarRec_PAL_sprintf(cmd, s_cpbs);
            break;
        case 1:
            s->step = 2;
            cmd = d->cmd;
            StarRec_PAL_sprintf(cmd, s_cpbr_test);
            break;
        case 2:
            s->step = 0;
            GPhoneSrv_Complete(d->srv, req, param);
            return;
        default:
            GPhoneSrv_Dispatch(d->srv, req, 5, 0);
            return;
        }
        s->job.cmd = cmd;
        s->job.cb = (void (*)(void *, unsigned int))Psc_PbSelectStep;
        GPhoneTask_Add(d->tasks, &d->seq.job, 10, 0, 3000);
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
}
