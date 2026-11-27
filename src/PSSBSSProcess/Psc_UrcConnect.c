/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscAtCmd {
    void *list;
    char *cmd;
};

struct PscJob {
    void *list;
    char *cmd;
    void *cb;
    struct PscAtCmd *at;
};

struct Psc {
    char pad0[0x1cc];
    char tasks[0x49c - 0x1cc];
    int f49c;
};

extern const char s_atd[] __asm__("d_08357c70");

int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int GPhoneTask_GetCurrent(void *l, struct PscJob **out) __asm__("FUN_08163820");
int GPhoneTask_Remove(void *l, struct PscJob *job, unsigned int delay) __asm__("FUN_08163518");
int PscJob_GetCb(struct PscJob *job, void (**cb)(struct Psc *d, unsigned int status)) __asm__("FUN_081a19a8");

void Psc_UrcConnect(struct Psc *d, char **p, int *status) __asm__("FUN_081859c8");

void Psc_UrcConnect(struct Psc *d, char **p, int *status)
{
    int dial = 0;
    struct PscJob *job;
    void (*cb)(struct Psc *d, unsigned int status);
    int r;

    GPhoneTask_GetCurrent(d->tasks, &job);
    if (job != 0) {
        if (job->at != 0)
            r = StarRec_PAL_strncmp(s_atd, job->at->cmd, 3);
        else
            r = StarRec_PAL_strncmp(s_atd, job->cmd, 3);
        if (r == 0)
            dial = 1;
        if (dial == 1) {
            GPhoneTask_Remove(d->tasks, job, 0);
            job->list = 0;
            PscJob_GetCb(job, &cb);
            if (cb != 0)
                cb(d, 0);
            d->f49c = 0;
        }
    }
}
