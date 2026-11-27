/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mot {
    char pad0[0x4b4];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Mot_UrcCcwa(struct Mot *d, char **p, int *status) __asm__("FUN_08191a08");

void Mot_UrcCcwa(struct Mot *d, char **p, int *status)
{
    if (**p == '(')
        *status = 2;
    else if (**p == '"')
        FUN_081a240c(d->clcc);
    else
        *status = 2;
}
