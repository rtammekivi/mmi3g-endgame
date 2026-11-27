/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp {
    char pad0[0x94];
    unsigned char features[4];
};

void GPhoneFlags_ParseBRSF(unsigned char *f, char **p, int *status) __asm__("FUN_08167560");

void Hfp_UrcBrsf(struct Hfp *d, char **p, int *status) __asm__("FUN_08170684");

void Hfp_UrcBrsf(struct Hfp *d, char **p, int *status)
{
    GPhoneFlags_ParseBRSF(d->features, p, status);
}
