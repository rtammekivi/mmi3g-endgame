/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    unsigned short line;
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
    char cmd[0x4cc - 0x3ac];
    char job4cc[4];
};

extern const char s_chld2x[] __asm__("s_08357b80");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void Psc_CallCtrlDone(void *d, unsigned int status) __asm__("FUN_08180ee8");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");
int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");

void Psc_SplitCall(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_081828cc");

void Psc_SplitCall(struct Psc *d, struct GPhoneReq *req)
{
    unsigned int line = req->line;

    if (d->job.list == 0) {
        if (line > 7) {
            GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        } else {
            StarRec_PAL_sprintf(d->cmd, s_chld2x, line);
            d->job.cmd = d->cmd;
            d->job.cb = Psc_CallCtrlDone;
            GPhoneTask_Add(d->tasks, &d->job, 500, 0, 2000);
            GPhoneTask_Trigger(d->tasks, d->job4cc);
        }
    }
}
