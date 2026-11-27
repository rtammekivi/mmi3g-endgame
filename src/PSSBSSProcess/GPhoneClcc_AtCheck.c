/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneClcc {
    char pad00[0x04];
    int (*check)(void *ctx, int res);
    void *ctx;
    char pad0c[0x48 - 0x0c];
    unsigned char *feat;
};

int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");

int GPhoneClcc_AtCheck(struct GPhoneClcc *c, int res) __asm__("FUN_081a246c");

int GPhoneClcc_AtCheck(struct GPhoneClcc *c, int res)
{
    int ret = 500;
    int r;

    switch (res) {
    case 0:
        GPhoneFlags_SetBit(c->feat, 19, 1);
        break;
    case 1:
        GPhoneFlags_SetBit(c->feat, 19, 0);
        ret = 0;
        break;
    }
    r = c->check(c->ctx, res);
    if (res != 0)
        r = ret;
    return r;
}
