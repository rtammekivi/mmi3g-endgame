/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    char pad0[0x6b0];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Hfp15_UrcCcwa(struct Hfp15 *d, char **p, int *status) __asm__("FUN_0818c694");

void Hfp15_UrcCcwa(struct Hfp15 *d, char **p, int *status)
{
    if (**p == '(')
        *status = 2;
    else if (**p == '"')
        FUN_081a240c(d->clcc);
    else
        *status = 2;
}
