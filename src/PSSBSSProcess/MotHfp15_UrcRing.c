/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotHfp15 {
    char pad0[0x574];
    char ring[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void MotHfp15_UrcRing(struct MotHfp15 *d, char **line, int *status) __asm__("FUN_08195a60");

void MotHfp15_UrcRing(struct MotHfp15 *d, char **line, int *status)
{
    FUN_081a240c(d->ring);
}
