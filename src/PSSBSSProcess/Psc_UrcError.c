/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscJob {
    void *list;
};

struct Psc {
    char pad0[0x1cc];
    char tasks[0x49c - 0x1cc];
    int f49c;
};

int GPhoneTask_GetCurrent(void *l, struct PscJob **out) __asm__("FUN_08163820");
int GPhoneTask_Remove(void *l, struct PscJob *job, unsigned int delay) __asm__("FUN_08163518");
int PscJob_GetCb(struct PscJob *job, void (**cb)(struct Psc *d, unsigned int status)) __asm__("FUN_081a19a8");

void Psc_UrcError(struct Psc *d, char **p, int *status) __asm__("FUN_081857c8");

void Psc_UrcError(struct Psc *d, char **p, int *status)
{
    struct PscJob *job;
    void (*cb)(struct Psc *d, unsigned int status);

    GPhoneTask_GetCurrent(d->tasks, &job);
    if (job != 0) {
        GPhoneTask_Remove(d->tasks, job, 0);
        job->list = 0;
        PscJob_GetCb(job, &cb);
        if (cb != 0)
            cb(d, 1);
        d->f49c = 0;
    }
}
