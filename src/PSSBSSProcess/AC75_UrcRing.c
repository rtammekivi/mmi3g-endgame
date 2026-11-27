/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0xebc];
    char ring[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void AC75_UrcRing(struct AC75 *d, char **line, int *status) __asm__("FUN_0816d2d0");

void AC75_UrcRing(struct AC75 *d, char **line, int *status)
{
    FUN_081a240c(d->ring);
}
