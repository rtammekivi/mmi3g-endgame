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

extern int hash_grow(HTab *h, unsigned int n) __asm__("FUN_0001770c");
extern unsigned int hash_lookup(HTab *h, unsigned int key) __asm__("FUN_00017588");

static inline HEnt *hash_free_slot(HTab *h, unsigned int key)
{
    unsigned int n;
    unsigned int step;
    HEnt *e;

    n = key % h->n;
    e = &h->tab[n];
    if (e->state == 1) {
        step = key % h->step + 1;
        n = (n + step) % h->n;
        e = &h->tab[n];
        while (e->state == 1) {
            n = (n + step) % h->n;
            e = &h->tab[n];
        }
    }
    return e;
}

int hash_num_insert(HTab *h, unsigned int key, unsigned int value) __asm__("FUN_000175c0");
int hash_num_insert(HTab *h, unsigned int key, unsigned int value)
{
    HEnt *e;
    int rc;

    if (h == 0)
        return -4;
    if (hash_lookup(h, key) != 0)
        return -5;
    if (h->used >= h->n * 97 / 100) {
        if (h->grow == 0)
            return -3;
        rc = hash_grow(h, h->n * 11 / 10 + 1);
        if (rc != 0)
            return rc;
    }
    e = hash_free_slot(h, key);
    if (e == 0)
        return -1;
    e->name = (const char *)key;
    e->key = value;
    e->state = 1;
    h->used++;
    return 0;
}
