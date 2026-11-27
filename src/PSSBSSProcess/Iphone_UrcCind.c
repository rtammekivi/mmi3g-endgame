/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Iphone {
    char pad0[0x3d4];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void Iphone_UrcCind(struct Iphone *d, char **p, int *status) __asm__("FUN_0819afbc");

void Iphone_UrcCind(struct Iphone *d, char **p, int *status)
{
    GPhoneInd_ParseCIND(d->ind, p, status);
}
