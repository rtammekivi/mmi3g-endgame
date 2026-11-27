/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AppleIphone {
    char pad0[0x440];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void AppleIphone_UrcCind(struct AppleIphone *d, char **p, int *status) __asm__("FUN_0819d824");

void AppleIphone_UrcCind(struct AppleIphone *d, char **p, int *status)
{
    GPhoneInd_ParseCIND(d->ind, p, status);
}
