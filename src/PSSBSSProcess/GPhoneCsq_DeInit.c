/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCsq {
    unsigned int open : 1;
    unsigned int : 31;
    char pad04[0x0c - 0x04];
    char job[0x2c - 0x0c];
};

unsigned char GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");

int GPhoneCsq_DeInit(struct GPhoneCsq *c) __asm__("FUN_081a375c");

int GPhoneCsq_DeInit(struct GPhoneCsq *c)
{
    if (!c->open)
        return -100;
    c->open = 0;
    return GPhoneJob_DeInit(c->job);
}
