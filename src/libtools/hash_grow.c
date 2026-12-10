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

extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern void internStarRec_PAL_free(void *p);
extern unsigned int fn_16ee8(unsigned int n) __asm__("FUN_00016ee8");
extern int fn_17368(void *t, const char *name, unsigned int key) __asm__("FUN_00017368");

int hash_grow(HTab *h, unsigned int n) __asm__("FUN_00017270");

typedef struct NT {
    unsigned int n;
    unsigned int cnt;
    unsigned int b;
    HEnt *tab;
    unsigned int pad;
} NT;

int hash_grow(HTab *h, unsigned int n)
{
    NT t;
    unsigned int b;
    HEnt *tab;
    int rc = -4;
    if (h != 0) {
        if (n == 0)
            n = h->a;
        rc = -3;
        if (h->a <= n) {
            unsigned int sz = fn_16ee8(n);
            unsigned int i;
            b = fn_16ee8(n / 3);
            if (sz == b)
                b -= 2;
            rc = -2;
            tab = internStarRec_PAL_calloc(12, sz);
            if (tab != 0) {
                t.n = sz;
                t.cnt = 0;
                t.b = b;
                t.tab = tab;
                rc = 0;
                {
                    register int off __asm__("r10");
                    i = 0;
                    if ((i < h->n) & (rc == 0)) {
                        off = 0;
                        do {
                            HEnt *e = (HEnt *)((char *)h->tab + off);
                            if (e->state == 1)
                                rc = fn_17368(&t, e->name, e->key);
                            off += 12;
                            i++;
                        } while ((i < h->n) & (rc == 0));
                    }
                }
                if (rc == 0) {
                    h->a = t.cnt;
                    h->n = sz;
                    h->b = b;
                    internStarRec_PAL_free(h->tab);
                    h->tab = tab;
                }
            }
        }
    }
    return rc;
}
