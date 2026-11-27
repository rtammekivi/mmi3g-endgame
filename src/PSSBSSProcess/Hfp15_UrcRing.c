/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    char pad0[0x6b0];
    char ring[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Hfp15_UrcRing(struct Hfp15 *d, char **line, int *status) __asm__("FUN_0818d564");

void Hfp15_UrcRing(struct Hfp15 *d, char **line, int *status)
{
    FUN_081a240c(d->ring);
}
