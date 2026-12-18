typedef struct {
    void *f0;
} Box;

static void pool_free(void *a, void *b);

int release_box3(void *a, Box **pp)
{
    if (pp != 0 && *pp != 0) {
        pool_free(a, (*pp)->f0);
        pool_free(a, *pp);
        *pp = 0;
    }
    return 0;
}
