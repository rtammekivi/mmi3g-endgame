typedef struct {
    char pad[12];
    void *f12;
    void *f16;
    void *f20;
    void **f24;
} Obj;

extern void pool_free(void *a, void *b);

int release_obj2(void *a, Obj **p, void **pp)
{
    int i;

    if (pp != 0 && *pp != 0) {
        pool_free(a, *pp);
        *pp = 0;
    }
    if (p == 0 || *p == 0)
        return 0;
    pool_free(a, (*p)->f12);
    pool_free(a, (*p)->f16);
    pool_free(a, (*p)->f20);
    if ((*p)->f24 != 0) {
        for (i = 0; i < 32; i++)
            pool_free(a, (*p)->f24[i]);
        pool_free(a, (*p)->f24);
    }
    pool_free(a, *p);
    *p = 0;
    return 0;
}
