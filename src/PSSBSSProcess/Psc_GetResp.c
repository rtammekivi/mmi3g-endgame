/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscJob {
    void *list;
    const char *cmd;
};

struct PscResp {
    char data[0x208];
    char used;
    char pad209[7];
};

struct Psc {
    char pad0[0x1cc];
    char tasks[0x378 - 0x1cc];
    struct PscJob job378;
    char pad380[0x9d8 - 0x380];
    struct PscResp resp[3];
    char pad1008[0x10e0 - 0x1008];
    struct PscJob job10e0;
};

extern const char s_empty[] __asm__("d_083576b5+3");

void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
int GPhoneTask_GetCurrent(void *l, struct PscJob **out) __asm__("FUN_08163820");

struct PscResp *Psc_GetResp(struct Psc *d, struct PscJob *job) __asm__("FUN_0818368c");

struct PscResp *Psc_GetResp(struct Psc *d, struct PscJob *job)
{
    struct PscResp *r = 0;
    struct PscJob *j = 0;

    if (job == 0)
        GPhoneTask_GetCurrent(d->tasks, &j);
    else
        j = job;
    if (j != 0) {
        if (j == &d->job378) {
            StarRec_PAL_memset(&d->resp[0], 0, sizeof d->resp[0]);
            j->cmd = s_empty;
            d->resp[0].used = 1;
            r = &d->resp[0];
        } else if (j == &d->job10e0) {
            StarRec_PAL_memset(&d->resp[1], 0, sizeof d->resp[1]);
            j->cmd = s_empty;
            d->resp[1].used = 1;
            r = &d->resp[1];
        } else {
            StarRec_PAL_memset(&d->resp[2], 0, sizeof d->resp[2]);
            d->resp[2].used = 1;
            r = &d->resp[2];
        }
    }
    return r;
}
