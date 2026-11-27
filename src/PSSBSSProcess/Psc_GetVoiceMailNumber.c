/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct PscAtJob {
    int state;
    const char *cmd;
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
};

extern const char s_csvm[] __asm__("s_08357c20");

void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");
void Psc_CsvmDone(struct Psc *d, unsigned int status) __asm__("FUN_08181704");

void Psc_GetVoiceMailNumber(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_0818357c");

void Psc_GetVoiceMailNumber(struct Psc *d, struct GPhoneReq *req)
{
    struct PscSeq *s = &d->seq;

    if (s->job.state == 0) {
        if (req->arg == 0) {
            GPhoneSrv_Dispatch(d->srv, req, 4, 0);
            return;
        }
        StarRec_PAL_memset(req->arg, 0, 88);
        s->job.cmd = s_csvm;
        s->job.cb = (void (*)(void *, unsigned int))Psc_CsvmDone;
        GPhoneTask_Add(d->tasks, &d->seq.job, 500, 0, 2000);
    }
}
