/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSia {
    char pad0[0x52c];
    char ind[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void GsmSia_UrcRing(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817fb80");

void GsmSia_UrcRing(struct GsmSia *h, char **line, int *status)
{
    FUN_081a240c(h->ind);
}
