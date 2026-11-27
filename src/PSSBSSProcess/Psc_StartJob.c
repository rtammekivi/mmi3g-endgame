/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscJobDef {
    unsigned short code;
    const char *cmd;
    void (*cb)(void *d, unsigned int status);
    unsigned short arg;
    unsigned int delay;
    unsigned int timeout;
};

struct PscJob {
    void *list;
    const char *cmd;
    void (*cb)(void *d, unsigned int status);
    const struct PscJobDef *def;
};

struct Psc {
    char pad0[0x1b8];
    int f1b8;
    char pad1bc[0x1cc - 0x1bc];
    char tasks[4];
};

int GPhoneTask_Remove(void *l, struct PscJob *job, unsigned int delay) __asm__("FUN_08163518");
int GPhoneTask_Add(void *l, struct PscJob *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

unsigned short Psc_StartJob(struct Psc *d, struct PscJob *job, const struct PscJobDef *def) __asm__("FUN_08181a64");

unsigned short Psc_StartJob(struct Psc *d, struct PscJob *job, const struct PscJobDef *def)
{
    short ret = 0;
    unsigned int timeout;
    int r;

    if (d == 0 || job == 0 || def == 0)
        ret = -1;
    if (job->list != 0) {
        GPhoneTask_Remove(d->tasks, job, 0);
        job->list = 0;
    }
    job->cmd = def->cmd;
    job->def = def;
    job->cb = def->cb;
    timeout = def->timeout;
    if (def->code == 0x144 && d->f1b8 == 2)
        timeout = 1000;
    r = GPhoneTask_Add(d->tasks, job, def->arg, def->delay, timeout);
    if (r != 0)
        ret = r == 1 ? -1 : -2;
    return ret;
}
