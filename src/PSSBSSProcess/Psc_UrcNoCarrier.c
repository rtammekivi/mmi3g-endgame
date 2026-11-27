/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct PscAtJob {
    void *list;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    unsigned int dial;
    char pad14[0x1cc - 0x14];
    char tasks[0x39c - 0x1cc];
    struct PscAtJob job;
    char pad3a8[0x49c - 0x3a8];
    int f49c;
    char pad4a0[0x4cc - 0x4a0];
    char job4cc[4];
};

int GPhoneTask_Remove(void *l, struct PscAtJob *job, unsigned int delay) __asm__("FUN_08163518");
int PscJob_GetCb(struct PscAtJob *job, void (**cb)(struct Psc *d, unsigned int status)) __asm__("FUN_081a19a8");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");

void Psc_UrcNoCarrier(struct Psc *d, char **p, int *status) __asm__("FUN_081858a4");

void Psc_UrcNoCarrier(struct Psc *d, char **p, int *status)
{
    struct PscAtJob *job = &d->job;
    void (*cb)(struct Psc *d, unsigned int status);

    if (d->dial == 10 || d->dial == 11) {
        GPhoneTask_Remove(d->tasks, job, 0);
        job->list = 0;
        PscJob_GetCb(job, &cb);
        if (cb != 0)
            cb(d, 1);
        d->f49c = 0;
    } else
        GPhoneSrv_SelectLine(d->srv, 2);
    GPhoneTask_Trigger(d->tasks, d->job4cc);
}
