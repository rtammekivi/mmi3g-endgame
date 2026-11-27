/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCpin {
    unsigned int open : 1;
    unsigned int : 2;
    unsigned int retry : 1;
    unsigned int : 28;
    int (*check)(void *ctx, int res);
    void *ctx;
    char at[0x48 - 0x0c];
    unsigned char *feat;
    char pad4c[0x7c - 0x4c];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneAtReq_Init(void *at, void *timer, int (*cb)(void *, int), void *ctx) __asm__("FUN_08167ba4");
int GPhoneCpin_AtCheck(void *ctx, int res) __asm__("FUN_081a3294");

int GPhoneCpin_Init(struct GPhoneCpin *c, void *timer, int (*check)(void *ctx, int res), void *ctx, unsigned char *feat, int retry) __asm__("FUN_081a2f9c");

int GPhoneCpin_Init(struct GPhoneCpin *c, void *timer, int (*check)(void *ctx, int res), void *ctx, unsigned char *feat, int retry)
{
    int ret = -100;

    if (!c->open) {
        StarRec_PAL_memset(c, 0, sizeof *c);
        c->check = check;
        c->feat = feat;
        c->ctx = ctx;
        c->retry = retry != 0;
        ret = GPhoneAtReq_Init(c->at, timer, GPhoneCpin_AtCheck, c);
        c->open = 1;
    }
    return ret;
}
