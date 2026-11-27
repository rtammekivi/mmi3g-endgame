/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: realloc=0x080457d4 malloc=0x08045300 free=0x08045e64 */
struct intset {
    int *v;
    unsigned n;
};

void qsort(void *base, unsigned n, unsigned size, int (*cmp)(const void *, const void *));
void *realloc(void *p, unsigned n);
void *malloc(unsigned n);
void free(void *p);

void intset_uniq(struct intset *s) __asm__("FUN_08083a80");
struct intset *intset_collect(int (*next)(void *ctx, int *val, int *state), void *ctx, struct intset *s) __asm__("FUN_08083b40");

struct intset *intset_collect(int (*next)(void *ctx, int *val, int *state), void *ctx, struct intset *s)
{
    int state = 0;
    int *v = 0;
    unsigned n = 0;
    int val;
    int *nv;

    while (next(ctx, &val, &state) == 0) {
        if ((n & 3) == 0) {
            nv = realloc(v, (n + 4) * 4);
            if (nv == 0)
                goto fail;
            v = nv;
        }
        v[n++] = val;
    }
    if (s == 0 && (s = malloc(8)) == 0) {
    fail:
        if (v)
            free(v);
        return 0;
    }
    s->v = v;
    s->n = n;
    intset_uniq(s);
    return s;
}
