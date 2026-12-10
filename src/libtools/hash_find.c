typedef struct HEnt {
    unsigned int key;
    const char *name;
    signed char state;
} HEnt;

typedef struct HTab {
    unsigned int n;
    unsigned int a;
    unsigned int b;
    HEnt *tab;
} HTab;

extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern unsigned int h_hash(const unsigned char *s, unsigned int n) __asm__("FUN_00016f70");

HEnt *h_find(HTab *h0, const char *s) __asm__("FUN_00016fdc");

HEnt *h_find(HTab *h0, const char *s)
{
    register HTab *h __asm__("r10") = h0;
    register unsigned int idx __asm__("r9");
    register unsigned int step __asm__("r11");
    HEnt *e;
    unsigned char st;

    idx = h_hash((const unsigned char *)s, h->n);
    e = &h->tab[idx];
    st = e->state;
    if (st != 0) {
        if (st != 2 && StarRec_PAL_strcmp(e->name, s) == 0)
            return e;
        step = h_hash((const unsigned char *)s, h->b) + 1;
        do {
            register unsigned int t __asm__("r7") = idx + step;
            register unsigned int n __asm__("r3") = h->n;
            idx = t;
            idx -= t / n * n;
            e = &h->tab[idx];
            if (e->state == 0)
                return e;
        } while (*(volatile signed char *)&e->state != 1 || StarRec_PAL_strcmp(e->name, s) != 0);
    }
    return e;
}
