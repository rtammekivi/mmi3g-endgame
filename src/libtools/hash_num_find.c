typedef struct HEnt {
    unsigned int key;
    const char *name;
    signed char state;
} HEnt;

typedef struct HTab {
    unsigned int n;
    unsigned int used;
    unsigned int step;
    HEnt *tab;
    signed char grow;
} HTab;

HEnt *hash_num_find(HTab *h, unsigned int key) __asm__("FUN_000170a4");
HEnt *hash_num_find(HTab *h, unsigned int key)
{
    unsigned int size = h->n;
    HEnt *tab;
    unsigned int n;
    unsigned int step;
    HEnt *e;
    unsigned char st;

    n = key % size;
    tab = h->tab;
    e = &tab[n];
    st = e->state;
    if (st != 0 && (st == 2 || key != (unsigned int)e->name)) {
        step = key % h->step + 1;
        n = (n + step) % size;
        e = &tab[n];
        while (e->state != 0) {
            if (*(volatile signed char *)&e->state == 1 && key == (unsigned int)e->name)
                break;
            n = (n + step) % h->n;
            e = &h->tab[n];
        }
    }
    return e;
}
