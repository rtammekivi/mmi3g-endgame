/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    char pad0[0x6b0];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Hfp15_IndCallSetup(struct Hfp15 *h, unsigned int n, int a, int v) __asm__("FUN_0818b44c");

void Hfp15_IndCallSetup(struct Hfp15 *h, unsigned int n, int a, int v)
{
    FUN_081a240c(h->clcc);
}
