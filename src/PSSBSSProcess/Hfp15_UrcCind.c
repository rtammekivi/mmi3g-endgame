/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    char pad0[0x58c];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void Hfp15_UrcCind(struct Hfp15 *d, char **p, int *status) __asm__("FUN_0818c700");

void Hfp15_UrcCind(struct Hfp15 *d, char **p, int *status)
{
    GPhoneInd_ParseCIND(d->ind, p, status);
}
