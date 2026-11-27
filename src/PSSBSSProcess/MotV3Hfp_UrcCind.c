/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotV3Hfp {
    char pad0[0x380];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void MotV3Hfp_UrcCind(struct MotV3Hfp *d, char **p, int *status) __asm__("FUN_0818f584");

void MotV3Hfp_UrcCind(struct MotV3Hfp *d, char **p, int *status)
{
    GPhoneInd_ParseCIND(d->ind, p, status);
}
