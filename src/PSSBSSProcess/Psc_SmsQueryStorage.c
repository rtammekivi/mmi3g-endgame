/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscAtJob {
    void *list;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    unsigned int f0 : 1;
    unsigned int f1 : 1;
    unsigned int f2 : 1;
    unsigned int f3 : 1;
    unsigned int f4 : 1;
    unsigned int : 27;
    char pad4[0x1cc - 0x4];
    char tasks[0x39c - 0x1cc];
    struct PscAtJob job;
    char pad3a8[0x3ac - 0x3a8];
    char cmd[0x1108 - 0x3ac];
};

extern const char s_cpms_query[] __asm__("s_08357990");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

int Psc_SmsQueryStorage(struct Psc *d, void (*cb)(void *d, unsigned int status)) __asm__("FUN_081819dc");

int Psc_SmsQueryStorage(struct Psc *d, void (*cb)(void *d, unsigned int status))
{
    int ret = 0;
    char *cmd;

    if (d->job.list == 0) {
        cmd = d->cmd;
        StarRec_PAL_sprintf(cmd, s_cpms_query);
        d->job.cmd = cmd;
        d->job.cb = cb;
        if (GPhoneTask_Add(d->tasks, &d->job, 10, 0, 5000) != 0)
            ret = -2;
        else {
            d->f4 = 0;
            d->f2 = 1;
        }
    }
    return ret;
}
