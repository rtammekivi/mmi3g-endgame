/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10Clcc {
    char pad0[0x588];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Hfp10Clcc_IndCallSetup(struct Hfp10Clcc *h, unsigned int n, int a, int v) __asm__("FUN_081964f0");

void Hfp10Clcc_IndCallSetup(struct Hfp10Clcc *h, unsigned int n, int a, int v)
{
    FUN_081a240c(h->clcc);
}
