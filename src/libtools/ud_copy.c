extern void *internStarRec_PAL_malloc(unsigned int n);
extern void internStarRec_PAL_free(void *p);
extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);

typedef struct UniCopy {
    unsigned int count;
    void *table;
} UniCopy;

int Unicode_Data_Copy(UniCopy *src, UniCopy **out)
{
    UniCopy *p;
    unsigned int n;

    if (src == 0 || out == 0)
        return 0x501;
    p = internStarRec_PAL_malloc(8);
    if (p == 0)
        return 0x510;
    p->table = internStarRec_PAL_malloc(src->count << 4);
    if (p->table == 0) {
        internStarRec_PAL_free(p);
        return 0x510;
    }
    n = src->count;
    p->count = n;
    StarRec_PAL_memcpy(p->table, src->table, n << 4);
    *out = p;
    return 0;
}
