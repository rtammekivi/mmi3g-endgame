/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N6310 {
    char pad0[0x640];
    char creg[4];
};

int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");

void N6310_IndService(struct N6310 *h, unsigned int n, int a, int v) __asm__("FUN_081766a4");

void N6310_IndService(struct N6310 *h, unsigned int n, int a, int v)
{
    FUN_081a34c0(h->creg);
}
