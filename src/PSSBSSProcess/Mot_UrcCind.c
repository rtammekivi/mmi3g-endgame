/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mot {
    char pad0[0x390];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void Mot_UrcCind(struct Mot *d, char **p, int *status) __asm__("FUN_08191ab8");

void Mot_UrcCind(struct Mot *d, char **p, int *status)
{
    GPhoneInd_ParseCIND(d->ind, p, status);
}
