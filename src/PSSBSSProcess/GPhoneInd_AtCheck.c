/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneInd {
    char pad00[0x04];
    int (*check)(void *ctx, int res);
    void *ctx;
    char pad0c[0x4c - 0x0c];
    unsigned char *feat;
};

int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");

int GPhoneInd_AtCheck(struct GPhoneInd *ind, int res) __asm__("FUN_08167b14");

int GPhoneInd_AtCheck(struct GPhoneInd *ind, int res)
{
    int ret = 60000;

    switch (res) {
    case 0:
        GPhoneFlags_SetBit(ind->feat, 11, 1);
        break;
    case 1:
        GPhoneFlags_SetBit(ind->feat, 11, 0);
        ret = 0;
        break;
    }
    if (ind->check != 0)
        ret = ind->check(ind->ctx, res);
    return ret;
}
