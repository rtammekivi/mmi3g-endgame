/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    char pad0[0x774];
    char creg[4];
};

int FUN_081a34c0(void *t) __asm__("FUN_081a34c0");

void Hfp15_IndService(struct Hfp15 *h, unsigned int n, int a, int v) __asm__("FUN_0818b484");

void Hfp15_IndService(struct Hfp15 *h, unsigned int n, int a, int v)
{
    FUN_081a34c0(h->creg);
}
