typedef struct {
    char pad[400];
    void **f400;
} Slots;

static void pool_free(void *a, void *b);

int release_slots(void *a, Slots **pp, void **rr)
{
    int i;

    if (rr != 0 && *rr != 0) {
        pool_free(a, *rr);
        *rr = 0;
    }
    if (pp != 0 && *pp != 0) {
        if ((*pp)->f400 != 0) {
            for (i = 0; i < 32; i++)
                pool_free(a, (*pp)->f400[i]);
            pool_free(a, (*pp)->f400);
        }
        pool_free(a, *pp);
        *pp = 0;
    }
    return 0;
}
