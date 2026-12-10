extern void internStarRec_PAL_free(void *p);

typedef struct Pair {
    void *a;
    void *b;
} Pair;

void free_pair_ptr(Pair **h) __asm__("FUN_00025b58");

void free_pair_ptr(Pair **h)
{
    if (h != 0 && *h != 0) {
        internStarRec_PAL_free((*h)->a);
        internStarRec_PAL_free((*h)->b);
        internStarRec_PAL_free(*h);
    }
}
