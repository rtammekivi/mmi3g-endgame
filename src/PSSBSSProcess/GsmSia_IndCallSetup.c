/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSia {
    char pad0[0x52c];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void GsmSia_IndCallSetup(struct GsmSia *h, unsigned int n, int a, int v) __asm__("FUN_0817d3fc");

void GsmSia_IndCallSetup(struct GsmSia *h, unsigned int n, int a, int v)
{
    FUN_081a240c(h->clcc);
}
