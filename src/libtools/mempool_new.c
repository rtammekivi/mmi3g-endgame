typedef struct Pool {
    void *head;
    int size;
    int count;
    int used;
    char *name;
} Pool;

extern int StarRec_PAL_strlen(const char *s);
extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern void *internStarRec_PAL_malloc(unsigned int n);
extern void internStarRec_PAL_free(void *p);
extern int mp_grow(Pool *p);

Pool *mempool_newpool(int size, int count, int n, const char *name)
{
    char *buf = internStarRec_PAL_malloc(StarRec_PAL_strlen(name) + 1);
    Pool *p = internStarRec_PAL_malloc(20);
    int i;

    while (p == 0 || buf == 0) {
        internStarRec_PAL_free(p);
        internStarRec_PAL_free(buf);
        return 0;
    }
    p->head = 0;
    p->used = 0;
    p->size = size;
    p->count = count;
    p->name = StarRec_PAL_strcpy(buf, name);
    for (i = 0; i < n; i++)
        mp_grow(p);
    return p;
}
