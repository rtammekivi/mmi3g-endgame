/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneInfo {
    unsigned int open : 1;
    unsigned int : 31;
    void *srv;
    char pad08[0x50 - 0x08];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

int GPhoneInfo_Init(struct GPhoneInfo *i, void *list, void *srv) __asm__("FUN_081a5968");
int GPhoneInfo_DeInit(struct GPhoneInfo *i) __asm__("FUN_081a59ac");

int GPhoneInfo_Init(struct GPhoneInfo *i, void *list, void *srv)
{
    int ret = 0;
    if (i->open)
        ret = -100;
    else {
        StarRec_PAL_memset(i, 0, sizeof *i);
        i->srv = srv;
        i->open = 1;
    }
    return ret;
}

int GPhoneInfo_DeInit(struct GPhoneInfo *i)
{
    int ret = 0;
    if (!i->open)
        ret = -100;
    else
        i->open = 0;
    return ret;
}
