/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N3230 {
    char pad0[0x830];
    char creg[4];
};

int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");

void N3230_IndService(struct N3230 *h, unsigned int n, int a, int v) __asm__("FUN_081740dc");

void N3230_IndService(struct N3230 *h, unsigned int n, int a, int v)
{
    FUN_081a34c0(h->creg);
}
