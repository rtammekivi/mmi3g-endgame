extern void *internStarRec_PAL_realloc(void *p, unsigned int n);
extern void internStarRec_PAL_free(void *p);

typedef struct UcGrow {
    unsigned int n;
    void *a;
    void *b;
    void *c;
} UcGrow;

int uc_grow(UcGrow *h) __asm__("FUN_00021c04");

int uc_grow(UcGrow *h)
{
    unsigned int n;
    void *a, *b, *c;

    if (h == 0)
        return 0x501;
    n = (h->n * 5) / 4 + 10;
    a = internStarRec_PAL_realloc(h->a, n * 4);
    b = internStarRec_PAL_realloc(h->b, n * 2);
    c = internStarRec_PAL_realloc(h->c, n);
    if (a == 0 || b == 0 || c == 0) {
        internStarRec_PAL_free(a);
        internStarRec_PAL_free(b);
        internStarRec_PAL_free(c);
        return 0x510;
    }
    h->n = n;
    h->a = a;
    h->b = b;
    h->c = c;
    return 0;
}
