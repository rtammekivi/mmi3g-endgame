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

int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneJob_Resend(void *j, unsigned int delay) __asm__("FUN_08167318");

void GPhoneCbc_Done(struct GPhoneCbc *c, unsigned int status) __asm__("FUN_081a6a48");

void GPhoneCbc_Done(struct GPhoneCbc *c, unsigned int status)
{
    if (!c->hold && GPhoneFlags_TestBit(c->flags, 10))
        GPhoneJob_Resend(c->job, c->period);
}
