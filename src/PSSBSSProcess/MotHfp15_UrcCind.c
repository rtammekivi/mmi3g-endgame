/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotHfp15 {
    char pad0[0x450];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void MotHfp15_UrcCind(struct MotHfp15 *d, char **p, int *status) __asm__("FUN_081949ac");

void MotHfp15_UrcCind(struct MotHfp15 *d, char **p, int *status)
{
    GPhoneInd_ParseCIND(d->ind, p, status);
}
