/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotHfp15 {
    char pad0[0x94];
    char flags[4];
};

int GPhoneFlags_ParseCHLD(void *s, char **p, int *status) __asm__("FUN_081675a4");

void MotHfp15_UrcChld(struct MotHfp15 *d, char **p, int *status) __asm__("FUN_08194974");

void MotHfp15_UrcChld(struct MotHfp15 *d, char **p, int *status)
{
    GPhoneFlags_ParseCHLD(d->flags, p, status);
}
