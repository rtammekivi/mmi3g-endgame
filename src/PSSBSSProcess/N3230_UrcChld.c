/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N3230 {
    char pad0[0x94];
    unsigned char features[4];
};

void GPhoneFlags_ParseCHLD(unsigned char *f, char **p, int *status) __asm__("FUN_081675a4");

void N3230_UrcChld(struct N3230 *h, char **line, int *status) __asm__("FUN_081751d4");

void N3230_UrcChld(struct N3230 *h, char **line, int *status)
{
    GPhoneFlags_ParseCHLD(h->features, line, status);
}
