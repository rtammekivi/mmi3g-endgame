/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotHfp15 {
    char pad0[0x450];
    char ind[4];
};

int GPhoneInd_ParseCIEV(void *s, char **p, int *status) __asm__("FUN_08167898");

void MotHfp15_UrcCiev(struct MotHfp15 *d, char **p, int *status) __asm__("FUN_08194990");

void MotHfp15_UrcCiev(struct MotHfp15 *d, char **p, int *status)
{
    GPhoneInd_ParseCIEV(d->ind, p, status);
}
