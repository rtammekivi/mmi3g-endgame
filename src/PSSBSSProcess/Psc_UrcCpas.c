/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc {
    char pad0[0x4f8];
    unsigned int activity;
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");

void Psc_UrcCpas(struct Psc *d, char **p, int *status) __asm__("FUN_08184b0c");

void Psc_UrcCpas(struct Psc *d, char **p, int *status)
{
    unsigned int v = 0;

    GPhoneParse_UInt(p, status, &v, 0);
    if (*status == 1)
        d->activity = v;
}
