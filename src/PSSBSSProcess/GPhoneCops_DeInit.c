/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCops {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int : 29;
    char pad04[0x0c - 0x04];
    char chan[0x2c - 0x0c];
};

unsigned char GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");

int GPhoneCops_DeInit(struct GPhoneCops *r) __asm__("FUN_081a2bec");

int GPhoneCops_DeInit(struct GPhoneCops *r)
{
    if (!r->open)
        return -100;
    r->open = 0;
    return GPhoneJob_DeInit(r->chan);
}
