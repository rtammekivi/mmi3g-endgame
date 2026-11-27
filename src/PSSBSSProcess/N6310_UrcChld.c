/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N6310 {
    char pad0[0x94];
    unsigned char features[4];
};

void GPhoneFlags_ParseCHLD(unsigned char *f, char **p, int *status) __asm__("FUN_081675a4");

void N6310_UrcChld(struct N6310 *h, char **line, int *status) __asm__("FUN_081777ec");

void N6310_UrcChld(struct N6310 *h, char **line, int *status)
{
    GPhoneFlags_ParseCHLD(h->features, line, status);
}
