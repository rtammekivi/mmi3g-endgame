/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneClcc {
    unsigned int open : 1;
    unsigned int : 31;
    char pad04[0x0c - 0x04];
    char at[0x48 - 0x0c];
};

unsigned char GPhoneAtReq_DeInit(void *at) __asm__("FUN_08167c00");

int GPhoneClcc_DeInit(struct GPhoneClcc *c) __asm__("FUN_081a23b4");

int GPhoneClcc_DeInit(struct GPhoneClcc *c)
{
    if (!c->open)
        return -100;
    c->open = 0;
    return GPhoneAtReq_DeInit(c->at);
}
