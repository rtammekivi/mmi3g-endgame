/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp {
    char pad0[0x94];
    unsigned char features[4];
};

void GPhoneFlags_ParseCHLD(unsigned char *f, char **p, int *status) __asm__("FUN_081675a4");

void Hfp_UrcChld(struct Hfp *d, char **p, int *status) __asm__("FUN_081707dc");

void Hfp_UrcChld(struct Hfp *d, char **p, int *status)
{
    GPhoneFlags_ParseCHLD(d->features, p, status);
}
