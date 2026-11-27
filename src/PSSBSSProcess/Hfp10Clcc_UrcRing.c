/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10Clcc {
    char pad0[0x588];
    char ring[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Hfp10Clcc_UrcRing(struct Hfp10Clcc *d, char **line, int *status) __asm__("FUN_08198d00");

void Hfp10Clcc_UrcRing(struct Hfp10Clcc *d, char **line, int *status)
{
    FUN_081a240c(d->ring);
}
