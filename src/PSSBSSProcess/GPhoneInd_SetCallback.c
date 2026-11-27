/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef void (*GPhoneIndCb)(void *ctx, unsigned int n, int a, int v);

struct GPhoneInd {
    char pad00[0x08];
    void *ctx;
    char pad0c[0x50 - 0x0c];
    char tab[0xe0 - 0x50];
    GPhoneIndCb cb[17];
};

int GPhoneIndTab_GetValue(void *t, unsigned int n, int a) __asm__("FUN_081a1c46");

int GPhoneInd_SetCallback(struct GPhoneInd *ind, unsigned int n, GPhoneIndCb cb) __asm__("FUN_081677d8");

int GPhoneInd_SetCallback(struct GPhoneInd *ind, unsigned int n, GPhoneIndCb cb)
{
    int ret = 0;
    int v;

    if (n > 16)
        ret = -1;
    else {
        ind->cb[n] = cb;
        v = GPhoneIndTab_GetValue(ind->tab, n, 0);
        cb(ind->ctx, n, 0, v);
    }
    return ret;
}
