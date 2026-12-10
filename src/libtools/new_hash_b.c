extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern void internStarRec_PAL_free(void *p);
extern unsigned int hash_size(unsigned int n) __asm__("FUN_00016ee8");

typedef struct HashB {
    unsigned int size;
    int w4;
    unsigned int limit;
    void *tab;
    unsigned char flag;
} HashB;

HashB *new_hash_b(unsigned int n, unsigned char flag) __asm__("FUN_000178b8");

HashB *new_hash_b(unsigned int n, unsigned char flag)
{
    HashB *h = internStarRec_PAL_calloc(20, 1);

    if (h != 0) {
        h->size = hash_size(n);
        h->limit = hash_size(n / 3);
        if (h->size == h->limit)
            h->limit = h->size - 2;
        h->flag = flag;
        h->tab = internStarRec_PAL_calloc(12, h->size);
        if (h->tab == 0) {
            internStarRec_PAL_free(h);
            h = 0;
        }
    }
    return h;
}
