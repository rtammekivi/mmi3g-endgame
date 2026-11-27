/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
struct GPhoneCbc {
    unsigned int open : 1;
    unsigned int pending : 1;
    unsigned int hold : 1;
    unsigned int : 29;
    unsigned char *flags;
    void *list;
    char job[32];
    unsigned int arg;
    unsigned int timeout;
    unsigned int period;
};

extern char s_at_cbc[] __asm__("s_0835ab80");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
unsigned char GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneCbc *c, unsigned int status), struct GPhoneCbc *c) __asm__("FUN_081672e4");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

int GPhoneCbc_Init(struct GPhoneCbc *c, unsigned char *flags, void *list, unsigned int period, unsigned int arg, unsigned int timeout) __asm__("FUN_081a6854");
int GPhoneCbc_DeInit(struct GPhoneCbc *c) __asm__("FUN_081a68b8");
int GPhoneCbc_Poll(struct GPhoneCbc *c) __asm__("FUN_081a68e4");
int GPhoneCbc_Query(struct GPhoneCbc *c, int defer) __asm__("FUN_081a695c");
void GPhoneCbc_Done(struct GPhoneCbc *c, unsigned int status) __asm__("FUN_081a6a48");

int GPhoneCbc_Init(struct GPhoneCbc *c, unsigned char *flags, void *list, unsigned int period, unsigned int arg, unsigned int timeout)
{
    int ret = -100;
    if (!c->open) {
        StarRec_PAL_memset(c, 0, sizeof *c);
        c->arg = arg;
        c->flags = flags;
        c->timeout = timeout;
        c->list = list;
        c->period = period;
        ret = GPhoneJob_Init(c->job, list);
        c->open = 1;
    }
    return ret;
}

int GPhoneCbc_DeInit(struct GPhoneCbc *c)
{
    if (!c->open)
        return -100;
    c->open = 0;
    return GPhoneJob_DeInit(c->job);
}

int GPhoneCbc_Poll(struct GPhoneCbc *c)
{
    int ret = 0;
    if (c->pending) {
        c->hold = 0;
        if (GPhoneJob_GetState(c->job) == 0)
            ret = GPhoneJob_Start(c->job, s_at_cbc, c->arg, 0, c->timeout, GPhoneCbc_Done, c);
        else
            ret = GPhoneJob_Trigger(c->job);
    }
    return ret;
}

int GPhoneCbc_Query(struct GPhoneCbc *c, int defer)
{
    c->pending = 1;
    if (!defer)
        GPhoneCbc_Poll(c);
    else
        c->hold = 1;
    return 0;
}
