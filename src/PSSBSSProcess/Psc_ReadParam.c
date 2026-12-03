/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc {
    char pad0[0x120];
    char ind[0x1b0 - 0x120];
    unsigned int p16;
    unsigned int p22;
    unsigned int p3;
    unsigned int p9;
    char pad1c0[0x1c8 - 0x1c0];
    unsigned int p20;
    char pad1cc[0x4c0 - 0x1cc];
    char name[52];
};

struct PscParam {
    int id;
    union {
        unsigned int v;
        char s[52];
    } u;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_0804927c");
int GPhoneInd_Get(void *ind, int n, int *out) __asm__("FUN_081a1c46");

void Psc_ReadParam(struct Psc *d, struct PscParam *p) __asm__("FUN_08180ad0");

void Psc_ReadParam(struct Psc *d, struct PscParam *p)
{
    int v = 0;

    StarRec_PAL_memset(&p->u, 0, sizeof p->u);
    switch (p->id) {
    case 4:
        {
            register char *(*f)(char *, const char *) __asm__("r3") = StarRec_PAL_strcpy;
            f(p->u.s, d->name);
        }
        __asm__ volatile ("");
        return;
    case 16:
        p->u.v = d->p16;
        break;
    case 20:
        p->u.v = d->p20;
        break;
    case 21:
        GPhoneInd_Get(d->ind, 5, &v);
        if (v < 0)
            v = 0;
        p->u.v = v != 0;
        break;
    case 22:
        p->u.v = d->p22;
        break;
    case 3:
        p->u.v = d->p3;
        break;
    case 9:
        p->u.v = d->p9;
        break;
    default:
        p->id = 33;
        return;
    }
}
