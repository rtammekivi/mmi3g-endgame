/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
typedef void (*GPhoneIndCb)(void *ctx, unsigned int n, int old, int v);

struct GPhoneInd {
    char pad00[0x08];
    void *ctx;
    char pad0c[0xe0 - 0x0c];
    GPhoneIndCb cb[17];
};

void GPhoneInd_Changed(struct GPhoneInd *ind, unsigned int n, int old, int v) __asm__("FUN_08167b80");

void GPhoneInd_Changed(struct GPhoneInd *ind, unsigned int n, int old, int v)
{
    if (ind->cb[n] != 0)
        ind->cb[n](ind->ctx, n, old, v);
}
