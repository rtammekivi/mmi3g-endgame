/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneClcc {
    unsigned int open : 1;
    unsigned int : 31;
    int (*check)(void *ctx, int res);
    void *ctx;
    char at[0x48 - 0x0c];
    unsigned char *feat;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneAtReq_Init(void *at, void *timer, int (*cb)(void *, int), void *ctx) __asm__("FUN_08167ba4");
int GPhoneClcc_AtCheck(void *ctx, int res) __asm__("FUN_081a246c");

int GPhoneClcc_Init(struct GPhoneClcc *c, void *timer, int (*check)(void *ctx, int res), void *ctx, unsigned char *feat) __asm__("FUN_081a234c");

int GPhoneClcc_Init(struct GPhoneClcc *c, void *timer, int (*check)(void *ctx, int res), void *ctx, unsigned char *feat)
{
    int ret = -100;

    if (!c->open) {
        StarRec_PAL_memset(c, 0, sizeof *c);
        c->check = check;
        c->feat = feat;
        c->ctx = ctx;
        ret = GPhoneAtReq_Init(c->at, timer, GPhoneClcc_AtCheck, c);
        c->open = 1;
    }
    return ret;
}
