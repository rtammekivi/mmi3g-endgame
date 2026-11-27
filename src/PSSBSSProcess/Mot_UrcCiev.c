/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mot {
    char pad0[0x390];
    char ind[4];
};

int GPhoneInd_ParseCIEV(void *s, char **p, int *status) __asm__("FUN_08167898");

void Mot_UrcCiev(struct Mot *d, char **p, int *status) __asm__("FUN_08191a9c");

void Mot_UrcCiev(struct Mot *d, char **p, int *status)
{
    GPhoneInd_ParseCIEV(d->ind, p, status);
}
