/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCops {
    unsigned int open : 1;
    unsigned int : 31;
    void *ctx;
    void *list;
    char job[0x2c - 0x0c];
    int timeout;
    int retry;
    int delay;
    int numeric;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");

int GPhoneCops_Init(struct GPhoneCops *c, void *ctx, void *list, int delay, int timeout, int retry) __asm__("FUN_081a2b50");

int GPhoneCops_Init(struct GPhoneCops *c, void *ctx, void *list, int delay, int timeout, int retry)
{
    int ret = 0;

    if (c->open) {
        ret = -100;
    } else {
        StarRec_PAL_memset(c, 0, sizeof *c);
        c->timeout = timeout;
        c->numeric = 0;
        c->ctx = ctx;
        c->list = list;
        c->delay = delay;
        c->retry = retry;
        ret = GPhoneJob_Init(c->job, list);
        c->open = 1;
    }
    return ret;
}
