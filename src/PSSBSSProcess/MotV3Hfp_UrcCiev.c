/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotV3Hfp {
    char pad0[0x380];
    char ind[4];
};

int GPhoneInd_ParseCIEV(void *s, char **p, int *status) __asm__("FUN_08167898");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void MotV3Hfp_UrcCiev(struct MotV3Hfp *d, char **p, int *status) __asm__("FUN_0818f558");

void MotV3Hfp_UrcCiev(struct MotV3Hfp *d, char **p, int *status)
{
    GPhoneInd_ParseCIEV(d->ind, p, status);
    GPhoneInd_AtStart(d->ind);
}
