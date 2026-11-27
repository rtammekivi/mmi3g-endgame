/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotHfp15 {
    char pad0[0x574];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void MotHfp15_IndCallSetup(struct MotHfp15 *h, unsigned int n, int a, int v) __asm__("FUN_08192fe0");

void MotHfp15_IndCallSetup(struct MotHfp15 *h, unsigned int n, int a, int v)
{
    FUN_081a240c(h->clcc);
}
