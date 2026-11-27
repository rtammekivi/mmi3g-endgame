/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x73c];
    char csq[4];
};

void FUN_081a3788(void *r) __asm__("FUN_081a3788");

void SieHfp_IndSignal(struct SieHfp *h, unsigned int n, int a, int v) __asm__("FUN_0818830c");

void SieHfp_IndSignal(struct SieHfp *h, unsigned int n, int a, int v)
{
    FUN_081a3788(h->csq);
}
