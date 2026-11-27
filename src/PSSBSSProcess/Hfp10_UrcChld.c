/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10 {
    char pad0[0x9c];
    unsigned char features[4];
};

void GPhoneFlags_ParseCHLD(unsigned char *f, char **p, int *status) __asm__("FUN_081675a4");

void Hfp10_UrcChld(struct Hfp10 *h, char **line, int *status) __asm__("FUN_081726ec");

void Hfp10_UrcChld(struct Hfp10 *h, char **line, int *status)
{
    GPhoneFlags_ParseCHLD(h->features, line, status);
}
