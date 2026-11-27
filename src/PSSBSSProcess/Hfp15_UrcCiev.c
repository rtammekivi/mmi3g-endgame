/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    char pad0[0x58c];
    char ind[4];
};

int GPhoneInd_ParseCIEV(void *s, char **p, int *status) __asm__("FUN_08167898");

void Hfp15_UrcCiev(struct Hfp15 *d, char **p, int *status) __asm__("FUN_0818c6e4");

void Hfp15_UrcCiev(struct Hfp15 *d, char **p, int *status)
{
    GPhoneInd_ParseCIEV(d->ind, p, status);
}
