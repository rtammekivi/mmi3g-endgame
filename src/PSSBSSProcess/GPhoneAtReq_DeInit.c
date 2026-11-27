/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneAtReq {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int : 29;
    char pad04[0x10 - 0x04];
    char chan[0x30 - 0x10];
};

unsigned char GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");

int GPhoneAtReq_DeInit(struct GPhoneAtReq *r) __asm__("FUN_08167c00");

int GPhoneAtReq_DeInit(struct GPhoneAtReq *r)
{
    if (!r->open)
        return -100;
    r->open = 0;
    return GPhoneJob_DeInit(r->chan);
}
