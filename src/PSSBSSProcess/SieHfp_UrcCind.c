/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x4a0];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void SieHfp_UrcCind(struct SieHfp *d, char **p, int *status) __asm__("FUN_0818990c");

void SieHfp_UrcCind(struct SieHfp *d, char **p, int *status)
{
    GPhoneInd_ParseCIND(d->ind, p, status);
}
