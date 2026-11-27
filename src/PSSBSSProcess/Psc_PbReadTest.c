/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct PscAtJob {
    void *list;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    char pad0[0x1cc];
    char tasks[0x39c - 0x1cc];
    struct PscAtJob job;
    char pad3a8[0x3ac - 0x3a8];
    char cmd[4];
};

extern const char s_cpbs_test[] __asm__("s_08357bbc");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void Psc_CallCtrlDone(void *d, unsigned int status) __asm__("FUN_08180ee8");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_PbReadTest(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_08182c50");

void Psc_PbReadTest(struct Psc *d, struct GPhoneReq *req)
{
    if (d->job.list == 0) {
        StarRec_PAL_sprintf(d->cmd, s_cpbs_test);
        d->job.cmd = d->cmd;
        d->job.cb = Psc_CallCtrlDone;
        GPhoneTask_Add(d->tasks, &d->job, 10, 0, 3000);
    }
}
