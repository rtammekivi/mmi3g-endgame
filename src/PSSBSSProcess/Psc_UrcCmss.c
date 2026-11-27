/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscSlot {
    int id;
    int code;
};

struct Psc {
    unsigned int flags;
    char pad4[0xc - 0x4];
    struct PscSlot slot;
    char pad14[0x58 - 0x14];
    unsigned int index;
    char pad5c[0x39c - 0x5c];
    int jobState;
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");

void Psc_UrcCmss(struct Psc *d, char **p, int *status) __asm__("FUN_081847a8");

void Psc_UrcCmss(struct Psc *d, char **p, int *status)
{
    struct PscSlot *slot = &d->slot;
    unsigned int *index = &d->index;
    unsigned int v = 0;

    if (d->jobState != 3 || slot->code != 62) {
        d->flags |= 8;
        return;
    }
    GPhoneParse_UInt(p, status, &v, ',');
    if (*status == 1)
        *index = v;
    else
        d->flags |= 2;
}
