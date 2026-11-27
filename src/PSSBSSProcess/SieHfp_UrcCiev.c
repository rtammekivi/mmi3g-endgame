/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x4a0];
    char ind[4];
};

int GPhoneInd_ParseCIEV(void *s, char **p, int *status) __asm__("FUN_08167898");

void SieHfp_UrcCiev(struct SieHfp *d, char **p, int *status) __asm__("FUN_081898f0");

void SieHfp_UrcCiev(struct SieHfp *d, char **p, int *status)
{
    GPhoneInd_ParseCIEV(d->ind, p, status);
}
