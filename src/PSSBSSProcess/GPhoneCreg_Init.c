/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCreg {
    unsigned int open : 1;
    unsigned int : 31;
    unsigned char *flags;
    void *list;
    char job[0x2c - 0x0c];
    int timeout;
    int retry;
    int delay;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");

int GPhoneCreg_Init(struct GPhoneCreg *c, unsigned char *flags, void *list, int delay, int timeout, int retry) __asm__("FUN_081a3430");

int GPhoneCreg_Init(struct GPhoneCreg *c, unsigned char *flags, void *list, int delay, int timeout, int retry)
{
    int ret = -100;

    if (!c->open) {
        StarRec_PAL_memset(c, 0, sizeof *c);
        c->timeout = timeout;
        c->flags = flags;
        c->retry = retry;
        c->list = list;
        c->delay = delay;
        ret = GPhoneJob_Init(c->job, list);
        c->open = 1;
    }
    return ret;
}
