/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneClccList {
    unsigned int open : 1;
    unsigned int valid : 1;
    unsigned int : 30;
    char data[0x150 - 0x04];
    char pad150[0x15c - 0x150];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

int GPhoneClccList_Init(struct GPhoneClccList *l) __asm__("FUN_081a24d4");

int GPhoneClccList_Init(struct GPhoneClccList *l)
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
