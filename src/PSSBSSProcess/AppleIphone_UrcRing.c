/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AppleIphone {
    char pad0[0x564];
    char ind[4];
};

int FUN_081a240c(void *ind) __asm__("FUN_081a240c");

void AppleIphone_UrcRing(struct AppleIphone *h, char **line, int *status) __asm__("FUN_0819e770");

void AppleIphone_UrcRing(struct AppleIphone *h, char **line, int *status)
{
    FUN_081a240c(h->ind);
}
