/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x5c4];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void SieHfp_UrcClip(struct SieHfp *d, char **p, int *status) __asm__("FUN_08189bb8");

void SieHfp_UrcClip(struct SieHfp *d, char **p, int *status)
{
    if (**p == '(')
        *status = 2;
    else if (**p == '"')
        FUN_081a240c(d->clcc);
    else
        *status = 2;
}
