/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCops {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int busy : 1;
    unsigned int : 28;
    unsigned char *flags;
    void *list;
    char job[0x2c - 0x0c];
    int timeout;
    int retry;
    int delay;
};

extern const char s_ATCOPS[] __asm__("s_0835a6b8");

int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneJob_Start(void *j, const char *cmd, int timeout, int a, int retry, void (*cb)(void *), struct GPhoneCops *c) __asm__("FUN_081672e4");

void GPhoneCops_RespCB(void *p) __asm__("FUN_081a2f24");

void GPhoneCops_RespCB(void *p)
{
    struct GPhoneCops *c = p;
    int delay = c->delay;

    if (c->busy) {
        c->busy = 0;
        delay = 0;
    }
    if (!c->done) {
        if (GPhoneFlags_TestBit(c->flags, 20) != 0 || delay == 0)
            GPhoneJob_Start(c->job, s_ATCOPS, c->timeout, delay, c->retry, GPhoneCops_RespCB, c);
    }
}
