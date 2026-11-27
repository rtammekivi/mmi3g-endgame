/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCops {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int busy : 1;
    unsigned int : 28;
    void *ctx;
    void *list;
    char job[0x2c - 0x0c];
    int timeout;
    int retry;
    int delay;
    int numeric;
};

extern const char *const gphonecops_cmds[] __asm__("d_083b5708");

int GPhoneJob_Start(void *j, const char *cmd, int timeout, int a, int retry, int (*cb)(struct GPhoneCops *, int), struct GPhoneCops *c) __asm__("FUN_081672e4");
int GPhoneCops_RespCB(struct GPhoneCops *c, int res) __asm__("FUN_081a2f24");

int GPhoneCops_Start(struct GPhoneCops *c, int done) __asm__("FUN_081a2c18");

int GPhoneCops_Start(struct GPhoneCops *c, int done)
{
    int ret;

    c->armed = 1;
    if (c->numeric != 0)
        ret = GPhoneJob_Start(c->job, gphonecops_cmds[1], c->timeout, 0, c->retry, GPhoneCops_RespCB, c);
    else
        ret = GPhoneJob_Start(c->job, gphonecops_cmds[0], c->timeout, 0, c->retry, GPhoneCops_RespCB, c);
    c->busy = 1;
    if (done)
        c->done = 1;
    return ret;
}
