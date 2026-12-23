typedef struct HashEntry {
    unsigned int key;
    const char *name;
    signed char state;
} HashEntry;

typedef struct HashTable {
    unsigned int size;
    unsigned int count;
    unsigned int step;
    HashEntry *tab;
    unsigned int pad;
} HashTable;

extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern void internStarRec_PAL_free(void *p);
extern unsigned int hash_prime(unsigned int n) __asm__("FUN_00016ee8");
extern int hash_insert(HashTable *t, const char *name, unsigned int key) __asm__("FUN_000175c0");

int hash_grow(HashTable *h, unsigned int n) __asm__("FUN_0001770c");

int hash_grow(HashTable *h, unsigned int n)
{
    HashTable t;
    unsigned int step;
    HashEntry *tab;
    int rc = -4;

    if (h != 0) {
        if (n == 0)
            n = h->count;
        rc = -3;
        if (h->count <= n) {
            unsigned int size = hash_prime(n);
            unsigned int i;

            step = hash_prime(n / 3);
            if (size == step)
                step -= 2;
            rc = -2;
            tab = internStarRec_PAL_calloc(12, size);
            if (tab != 0) {
                t.size = size;
                t.count = 0;
                t.step = step;
                t.tab = tab;
                rc = 0;
                for (i = 0; (i < h->size) & (rc == 0); i++) {
                    if (h->tab[i].state == 1)
                        rc = hash_insert(&t, h->tab[i].name, h->tab[i].key);
                }
                if (rc == 0) {
                    h->count = t.count;
                    h->size = size;
                    h->step = step;
                    internStarRec_PAL_free(h->tab);
                    h->tab = tab;
                }
            }
        }
    }
    return rc;
}
