/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct PscSmsPdu {
    int len;
    char pad4[0xcc - 0x4];
    int scaLen;
};

struct GPhoneReq {
    int id;
    int code;
    struct PscSmsPdu *arg;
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
    char cmd[4];
};

extern const char s_cmgs[] __asm__("s_08357c04");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");
void Psc_SmsReqDone(struct Psc *d, unsigned int status) __asm__("FUN_08180f2c");

void Psc_SmsSend(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_081832ec");

void Psc_SmsSend(struct Psc *d, struct GPhoneReq *req)
{
    struct PscSeq *s = &d->seq;
    struct PscSmsPdu *pdu = req->arg;
    char *cmd;

    if (s->job.state == 0) {
        d->flags.busy = 0;
        d->flags.b6 = 0;
        cmd = d->cmd;
        StarRec_PAL_sprintf(cmd, s_cmgs, pdu->len - pdu->scaLen);
        s->job.cmd = cmd;
        s->job.cb = (void (*)(void *, unsigned int))Psc_SmsReqDone;
        GPhoneTask_Add(d->tasks, &d->seq.job, 10, 0, 10000);
    }
}
