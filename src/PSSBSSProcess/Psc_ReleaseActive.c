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
    char pad3a8[0x4cc - 0x3a8];
    char job4cc[4];
};

extern char s_chld1[] __asm__("s_08357b74");

void Psc_CallCtrlDone(void *d, unsigned int status) __asm__("FUN_08180ee8");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");
int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");

void Psc_ReleaseActive(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_08182854");

void Psc_ReleaseActive(struct Psc *d, struct GPhoneReq *req)
{
    if (d->job.list == 0) {
        d->job.cmd = s_chld1;
        d->job.cb = Psc_CallCtrlDone;
        GPhoneTask_Add(d->tasks, &d->job, 500, 0, 2000);
        GPhoneTask_Trigger(d->tasks, d->job4cc);
    }
}
