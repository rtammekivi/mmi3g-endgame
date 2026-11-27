/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    char pad0[0x94];
    char flags[4];
};

int GPhoneFlags_ParseCHLD(void *s, char **p, int *status) __asm__("FUN_081675a4");

void Hfp15_UrcChld(struct Hfp15 *d, char **p, int *status) __asm__("FUN_0818c6c8");

void Hfp15_UrcChld(struct Hfp15 *d, char **p, int *status)
{
    GPhoneFlags_ParseCHLD(d->flags, p, status);
}
