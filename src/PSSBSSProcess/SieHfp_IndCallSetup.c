/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x5c4];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void SieHfp_IndCallSetup(struct SieHfp *h, unsigned int n, int a, int v) __asm__("FUN_081882b8");

void SieHfp_IndCallSetup(struct SieHfp *h, unsigned int n, int a, int v)
{
    FUN_081a240c(h->clcc);
}
