/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSlccList {
    unsigned int open : 1;
    unsigned int valid : 1;
    unsigned int : 30;
    char data[0x154 - 0x04];
    char pad154[0x15c - 0x154];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

int GPhoneSlccList_Init(struct GPhoneSlccList *l) __asm__("FUN_081a281c");

int GPhoneSlccList_Init(struct GPhoneSlccList *l)
{
    int ret = 0;

    if (l->open) {
        ret = -100;
    } else {
        StarRec_PAL_memset(l, 0, sizeof *l);
        l->open = 1;
    }
    return ret;
}
