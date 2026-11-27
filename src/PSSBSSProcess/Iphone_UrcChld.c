/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Iphone {
    char pad0[0x94];
    char flags[4];
};

int GPhoneFlags_ParseCHLD(void *s, char **p, int *status) __asm__("FUN_081675a4");

void Iphone_UrcChld(struct Iphone *d, char **p, int *status) __asm__("FUN_0819af84");

void Iphone_UrcChld(struct Iphone *d, char **p, int *status)
{
    GPhoneFlags_ParseCHLD(d->flags, p, status);
}
