/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x704];
    char creg[4];
};

int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");

void SieHfp_IndService(struct SieHfp *h, unsigned int n, int a, int v) __asm__("FUN_081882f0");

void SieHfp_IndService(struct SieHfp *h, unsigned int n, int a, int v)
{
    FUN_081a34c0(h->creg);
}
