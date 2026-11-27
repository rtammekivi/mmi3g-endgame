/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscJob {
    void *list;
};

struct PscSim {
    int f0;
    int blocked;
};

struct Psc {
    char pad0[0x1cc];
    char tasks[0x1052 - 0x1cc];
    unsigned char simErr[3];
    char pad1055[0x10fc - 0x1055];
    struct PscSim sim;
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneTask_GetCurrent(void *l, struct PscJob **out) __asm__("FUN_08163820");
int GPhoneTask_Remove(void *l, struct PscJob *job, unsigned int delay) __asm__("FUN_08163518");
int PscJob_GetCb(struct PscJob *job, void (**cb)(struct Psc *d, unsigned int status)) __asm__("FUN_081a19a8");

void Psc_UrcCmeError(struct Psc *d, char **p, int *status) __asm__("FUN_08185af8");

void Psc_UrcCmeError(struct Psc *d, char **p, int *status)
{
    int v = -1;
    struct PscJob *job;
    void (*cb)(struct Psc *d, unsigned int status);
    struct PscSim *sim = &d->sim;

    sim->blocked = 0;
    if (GPhoneParse_UInt(p, status, &v, '\r') == 1) {
        switch (v) {
        case 10:
            d->simErr[0] = 0;
            d->simErr[1] = 0;
            d->simErr[2] = 0;
            break;
        case 11:
            d->simErr[0] = 1;
            d->simErr[1] = 0;
            d->simErr[2] = 0;
            break;
        case 14:
            sim->blocked = 1;
            break;
        }
    }
    GPhoneTask_GetCurrent(d->tasks, &job);
    if (job != 0) {
        GPhoneTask_Remove(d->tasks, job, 0);
        job->list = 0;
        PscJob_GetCb(job, &cb);
        if (cb != 0)
            cb(d, 1);
    }
}
