/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: qsort=0x0804521c realloc=0x080457d4 */
struct intset {
    int *v;
    unsigned n;
};

void qsort(void *base, unsigned n, unsigned size, int (*cmp)(const void *, const void *));
void *realloc(void *p, unsigned n);

int intset_cmp(const int *a, const int *b) __asm__("FUN_08083a60");
void intset_uniq(struct intset *s) __asm__("FUN_08083a80");

int intset_cmp(const int *a, const int *b)
{
    return *a - *b;
}

void intset_uniq(struct intset *s)
{
    unsigned n = s->n;
    int *v;
    unsigned i, j;

    if (n) {
        v = s->v;
        qsort(v, n, 4, (int (*)(const void *, const void *))intset_cmp);
        for (i = j = 0; i < n; j++) {
            if (i > j)
                v[j] = v[i];
            i++;
            for (; i < n; i++)
                if (v[i] != v[j])
                    break;
        }
        s->v = realloc(v, j * 4);
        s->n = j;
    }
}
