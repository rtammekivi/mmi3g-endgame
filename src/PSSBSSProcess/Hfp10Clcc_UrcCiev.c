/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10Clcc {
    char pad0[0x464];
    char ind[4];
};

int GPhoneInd_ParseCIEV(void *s, char **p, int *status) __asm__("FUN_08167898");

void Hfp10Clcc_UrcCiev(struct Hfp10Clcc *d, char **p, int *status) __asm__("FUN_08197dd0");

void Hfp10Clcc_UrcCiev(struct Hfp10Clcc *d, char **p, int *status)
{
    GPhoneInd_ParseCIEV(d->ind, p, status);
}
