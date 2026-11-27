/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mot {
    char pad0[0x4b4];
    char ring[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Mot_UrcRing(struct Mot *d, char **line, int *status) __asm__("FUN_081925a8");

void Mot_UrcRing(struct Mot *d, char **line, int *status)
{
    FUN_081a240c(d->ring);
}
