/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscCeer {
    int a;
    int b;
    int c;
};

struct PscSlot {
    int id;
    int code;
};

struct Psc {
    char pad0[0xc];
    struct PscSlot slot;
    char pad14[0x58 - 0x14];
    struct PscCeer result;
    char pad64[0x39c - 0x64];
    int jobState;
    char pad3a0[0x4c0 - 0x3a0];
    struct PscCeer cur;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
void Psc_Notify(struct Psc *d, int ev) __asm__("FUN_08180b98");

void Psc_UrcCeer(struct Psc *d, char **p, int *status) __asm__("FUN_08183b04");

void Psc_UrcCeer(struct Psc *d, char **p, int *status)
{
    struct PscSlot *slot = &d->slot;
    struct PscCeer *res = &d->result;
    struct PscCeer v;

    memset(&v, 0, sizeof v);
    GPhoneParse_UInt(p, status, &v.a, ',');
    GPhoneParse_UInt(p, status, &v.b, ',');
    GPhoneParse_UInt(p, status, &v.c, 0);
    if (*status == 1) {
        if (v.a != d->cur.a || v.b != d->cur.b || v.c != d->cur.c) {
            d->cur = v;
            Psc_Notify(d, 4);
        }
        if (d->jobState == 3 && slot->code == 28)
            *res = v;
    }
}
