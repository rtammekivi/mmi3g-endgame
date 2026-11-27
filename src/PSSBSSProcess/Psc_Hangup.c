/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    unsigned short line;
};

struct GPhoneSrvLine {
    int state;
    char pad4[0x16c - 0x4];
};

struct PscAtJob {
    void *list;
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
    char pad3a8[0x4cc - 0x3a8];
    char job4cc[4];
};

extern char s_chld0[] __asm__("s_08357b50");
extern char s_chup[] __asm__("s_08357b5c");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
void Psc_HangupDone(void *d, unsigned int status) __asm__("FUN_08181694");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");
int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");

void Psc_Hangup(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_0818269c");

void Psc_Hangup(struct Psc *d, struct GPhoneReq *req)
{
    struct PscSeq *s = &d->seq;
    unsigned int line = req->line;
    struct GPhoneSrvLine *calls;
    char *cmd;

    if (s->job.list == 0) {
        if (line > 7) {
            GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        } else {
            if (line != 0 && (GPhoneSrv_GetCalls(d->srv, &calls), calls[line - 1].state == 6))
                cmd = s_chld0;
            else
                cmd = s_chup;
            s->job.cmd = cmd;
            d->seq.job.cb = Psc_HangupDone;
            GPhoneTask_Add(d->tasks, &d->seq.job, 500, 0, 2000);
        }
        GPhoneTask_Trigger(d->tasks, d->job4cc);
    }
}
