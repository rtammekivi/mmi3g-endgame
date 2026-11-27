/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCreg {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int busy : 1;
    unsigned int urc : 1;
    unsigned int : 27;
    unsigned char *flags;
    void *list;
    char job[0x2c - 0x0c];
    int timeout;
    int retry;
    int delay;
};

extern const char s_ATCREG1[] __asm__("s_0835a788");
extern const char s_ATCREG[] __asm__("s_0835a77c");

int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneJob_Start(void *j, const char *cmd, int timeout, int a, int retry, void (*cb)(void *), void *c) __asm__("FUN_081672e4");

void GPhoneCreg_RespCB(void *p) __asm__("FUN_081a3638");

void GPhoneCreg_RespCB(void *p)
{
    struct GPhoneCreg *c = p;
    int delay = c->delay;

    if (!c->busy) {
        if (!c->urc) {
            if (GPhoneJob_Start(c->job, s_ATCREG1, c->timeout, 0, c->retry, GPhoneCreg_RespCB, c) == 0) {
                c->busy = 1;
                c->urc = 1;
            }
        }
    } else {
        delay = 5000;
        c->busy = 0;
    }
    if (!c->busy) {
        if (!c->done) {
            if (GPhoneFlags_TestBit(c->flags, 21) != 0) {
                c->busy = 0;
                GPhoneJob_Start(c->job, s_ATCREG, c->timeout, delay, c->retry, GPhoneCreg_RespCB, c);
            }
        }
    }
}
