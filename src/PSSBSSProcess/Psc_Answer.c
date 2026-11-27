/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscAtJob {
    void *list;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    char pad0[0x1cc];
    char tasks[0x39c - 0x1cc];
    struct PscAtJob job;
};

extern char s_ata[] __asm__("s_083579c0");

void Psc_AnswerDone(void *d, unsigned int status) __asm__("FUN_08180d00");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_Answer(struct Psc *d) __asm__("FUN_08181efc");

void Psc_Answer(struct Psc *d)
{
    if (d->job.list == 0) {
        d->job.cmd = s_ata;
        d->job.cb = Psc_AnswerDone;
        GPhoneTask_Add(d->tasks, &d->job, 500, 0, 2000);
    }
}
