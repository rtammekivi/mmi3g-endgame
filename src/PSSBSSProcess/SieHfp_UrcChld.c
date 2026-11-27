/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x11c];
    char flags[4];
};

int GPhoneFlags_ParseCHLD(void *s, char **p, int *status) __asm__("FUN_081675a4");

void SieHfp_UrcChld(struct SieHfp *d, char **p, int *status) __asm__("FUN_081898d4");

void SieHfp_UrcChld(struct SieHfp *d, char **p, int *status)
{
    GPhoneFlags_ParseCHLD(d->flags, p, status);
}
