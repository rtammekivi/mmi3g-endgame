/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
struct GPhoneCsq {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int : 29;
    unsigned char *flags;
    void *list;
    char job[0x2c - 0x0c];
    int timeout;
    int retry;
    int delay;
};

int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneJob_Restart(void *j, int delay) __asm__("FUN_08167318");

void GPhoneCsq_RespCB(void *p) __asm__("FUN_081a3908");

void GPhoneCsq_RespCB(void *p)
{
    struct GPhoneCsq *c = p;

    if (!c->done) {
        if (GPhoneFlags_TestBit(c->flags, 22) != 0)
            GPhoneJob_Restart(c->job, c->delay);
    }
}
