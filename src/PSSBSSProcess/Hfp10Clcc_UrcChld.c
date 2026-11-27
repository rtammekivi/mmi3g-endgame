/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10Clcc {
    char pad0[0x94];
    char flags[4];
};

int GPhoneFlags_ParseCHLD(void *s, char **p, int *status) __asm__("FUN_081675a4");

void Hfp10Clcc_UrcChld(struct Hfp10Clcc *d, char **p, int *status) __asm__("FUN_08197db4");

void Hfp10Clcc_UrcChld(struct Hfp10Clcc *d, char **p, int *status)
{
    GPhoneFlags_ParseCHLD(d->flags, p, status);
}
