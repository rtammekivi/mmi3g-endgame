/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AppleIphone {
    char pad0[0x564];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void AppleIphone_IndCallSetup(struct AppleIphone *h, unsigned int n, int a, int v) __asm__("FUN_0819c298");

void AppleIphone_IndCallSetup(struct AppleIphone *h, unsigned int n, int a, int v)
{
    FUN_081a240c(h->clcc);
}
