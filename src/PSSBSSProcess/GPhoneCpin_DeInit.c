/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCpin {
    unsigned int open : 1;
    unsigned int : 31;
    char pad04[0x0c - 0x04];
    char at[0x48 - 0x0c];
};

unsigned char GPhoneAtReq_DeInit(void *at) __asm__("FUN_08167c00");

int GPhoneCpin_DeInit(struct GPhoneCpin *c) __asm__("FUN_081a301c");

int GPhoneCpin_DeInit(struct GPhoneCpin *c)
{
    if (!c->open)
        return -100;
    c->open = 0;
    return GPhoneAtReq_DeInit(c->at);
}
