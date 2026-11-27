/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhonePb {
    unsigned int open : 1;
    unsigned int : 31;
    char pad04[0x0c - 0x04];
    void *ctx;
    void *srv;
    char job[0x34 - 0x14];
    int timeout;
    int retry;
    void *arg;
    char pad40[0x108 - 0x40];
    int maxLen;
    char pad10c[0x164 - 0x10c];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");

int GPhonePb_Init(struct GPhonePb *p, void *list, void *srv, void *ctx, int timeout, int retry, void *arg) __asm__("FUN_081a3944");

int GPhonePb_Init(struct GPhonePb *p, void *list, void *srv, void *ctx, int timeout, int retry, void *arg)
{
    int ret = -100;

    if (!p->open) {
        StarRec_PAL_memset(p, 0, sizeof *p);
        p->srv = srv;
        p->maxLen = 12;
        p->timeout = timeout;
        p->ctx = ctx;
        p->retry = retry;
        p->arg = arg;
        ret = GPhoneJob_Init(p->job, list);
        p->open = 1;
    }
    return ret;
}
