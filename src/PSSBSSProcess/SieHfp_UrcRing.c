/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x5c4];
    char ring[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void SieHfp_UrcRing(struct SieHfp *d, char **line, int *status) __asm__("FUN_0818a84c");

void SieHfp_UrcRing(struct SieHfp *d, char **line, int *status)
{
    FUN_081a240c(d->ring);
}
