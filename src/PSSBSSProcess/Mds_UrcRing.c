/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0x77c];
    char ind[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Mds_UrcRing(struct Mds *h, char **line, int *status) __asm__("FUN_0817c34c");

void Mds_UrcRing(struct Mds *h, char **line, int *status)
{
    FUN_081a240c(h->ind);
}
