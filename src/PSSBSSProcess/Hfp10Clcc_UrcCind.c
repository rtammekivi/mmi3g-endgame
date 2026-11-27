/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10Clcc {
    char pad0[0x464];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void Hfp10Clcc_UrcCind(struct Hfp10Clcc *d, char **p, int *status) __asm__("FUN_08197dec");

void Hfp10Clcc_UrcCind(struct Hfp10Clcc *d, char **p, int *status)
{
    GPhoneInd_ParseCIND(d->ind, p, status);
}
