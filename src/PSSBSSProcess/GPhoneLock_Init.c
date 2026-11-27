/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneLock {
    unsigned int open : 1;
    unsigned int : 31;
    void *srv;
    char pad08[0x48 - 0x08];
    int f48;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

int GPhoneLock_Init(struct GPhoneLock *l, void *srv) __asm__("FUN_081a6254");
int GPhoneLock_DeInit(struct GPhoneLock *l) __asm__("FUN_081a629c");

int GPhoneLock_Init(struct GPhoneLock *l, void *srv)
{
    int ret = 0;
    if (l->open)
        ret = -100;
    else {
        StarRec_PAL_memset(l, 0, sizeof *l);
        l->f48 = 0;
        l->srv = srv;
        l->open = 1;
    }
    return ret;
}

int GPhoneLock_DeInit(struct GPhoneLock *l)
{
    int ret = 0;
    if (!l->open)
        ret = -100;
    else
        l->open = 0;
    return ret;
}
