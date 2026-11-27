/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhonePb {
    unsigned int open : 1;
    unsigned int : 31;
    char pad04[0x14 - 0x04];
    char job[0x34 - 0x14];
};

unsigned char GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");

int GPhonePb_DeInit(struct GPhonePb *c) __asm__("FUN_081a39b4");

int GPhonePb_DeInit(struct GPhonePb *c)
{
    if (!c->open)
        return -100;
    c->open = 0;
    return GPhoneJob_DeInit(c->job);
}
