/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AppleIphone {
    char pad0[0x440];
    char ind[4];
};

int GPhoneInd_ParseCIEV(void *s, char **p, int *status) __asm__("FUN_08167898");

void AppleIphone_UrcCiev(struct AppleIphone *d, char **p, int *status) __asm__("FUN_0819d808");

void AppleIphone_UrcCiev(struct AppleIphone *d, char **p, int *status)
{
    GPhoneInd_ParseCIEV(d->ind, p, status);
}
