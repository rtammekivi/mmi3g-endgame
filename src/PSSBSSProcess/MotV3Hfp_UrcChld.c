/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotV3Hfp {
    char pad0[0x94];
    char flags[4];
};

int GPhoneFlags_ParseCHLD(void *s, char **p, int *status) __asm__("FUN_081675a4");

void MotV3Hfp_UrcChld(struct MotV3Hfp *d, char **p, int *status) __asm__("FUN_0818f53c");

void MotV3Hfp_UrcChld(struct MotV3Hfp *d, char **p, int *status)
{
    GPhoneFlags_ParseCHLD(d->flags, p, status);
}
