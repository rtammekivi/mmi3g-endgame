/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCpin {
    char pad00[0x0c];
    char at[0x48 - 0x0c];
};

unsigned char GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");
unsigned char GPhoneAtReq_Cancel(void *r) __asm__("FUN_08167d50");

int GPhoneCpin_AtStart(struct GPhoneCpin *c) __asm__("FUN_081a3070");
int GPhoneCpin_AtCancel(struct GPhoneCpin *c) __asm__("FUN_081a3088");

int GPhoneCpin_AtStart(struct GPhoneCpin *c)
{
    return GPhoneAtReq_Start(c->at);
}

int GPhoneCpin_AtCancel(struct GPhoneCpin *c)
{
    return GPhoneAtReq_Cancel(c->at);
}
