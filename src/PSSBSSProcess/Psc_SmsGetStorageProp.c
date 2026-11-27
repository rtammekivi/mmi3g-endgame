/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq;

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
    char pad8[0x58 - 0x8];
    char param[0x1cc - 0x58];
    char tasks[0x37c - 0x1cc];
    struct PscSeq seq;
    char pad3a8[0x3ac - 0x3a8];
    char cmd[4];
};

extern const char s_cpms_test[] __asm__("s_08357870");

void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");
void Psc_SmsReqDone(struct Psc *d, unsigned int status) __asm__("FUN_08180f2c");

void Psc_SmsGetStorageProp(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_08183374");

void Psc_SmsGetStorageProp(struct Psc *d, struct GPhoneReq *req)
{
    struct PscSeq *s = &d->seq;
    char *cmd;

    if (s->job.state == 0) {
        StarRec_PAL_memset(d->param, 0, 60);
        cmd = d->cmd;
        StarRec_PAL_sprintf(cmd, s_cpms_test);
        s->job.cmd = cmd;
        s->job.cb = (void (*)(void *, unsigned int))Psc_SmsReqDone;
        GPhoneTask_Add(d->tasks, &d->seq.job, 10, 0, 10000);
    }
}
