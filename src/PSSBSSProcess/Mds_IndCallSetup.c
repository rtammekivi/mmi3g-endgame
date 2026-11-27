/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0x77c];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Mds_IndCallSetup(struct Mds *h, unsigned int n, int a, int v) __asm__("FUN_08178868");

void Mds_IndCallSetup(struct Mds *h, unsigned int n, int a, int v)
{
    FUN_081a240c(h->clcc);
}
