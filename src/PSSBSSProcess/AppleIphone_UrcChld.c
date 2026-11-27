/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AppleIphone {
    char pad0[0x94];
    char flags[4];
};

int GPhoneFlags_ParseCHLD(void *s, char **p, int *status) __asm__("FUN_081675a4");

void AppleIphone_UrcChld(struct AppleIphone *d, char **p, int *status) __asm__("FUN_0819d7ec");

void AppleIphone_UrcChld(struct AppleIphone *d, char **p, int *status)
{
    GPhoneFlags_ParseCHLD(d->flags, p, status);
}
