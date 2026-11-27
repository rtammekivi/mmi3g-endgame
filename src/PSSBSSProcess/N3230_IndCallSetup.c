/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N3230 {
    char pad0[0x4b4];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void N3230_IndCallSetup(struct N3230 *h, unsigned int n, int a, int v) __asm__("FUN_081740c0");

void N3230_IndCallSetup(struct N3230 *h, unsigned int n, int a, int v)
{
    FUN_081a240c(h->clcc);
}
