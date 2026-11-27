/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: realloc=0x080457d4 memcpy=0x0804524c bsearch=0x080451ec */
struct intset {
    int *v;
    unsigned n;
};

void *realloc(void *p, unsigned n);
void *memcpy(void *d, const void *s, unsigned n);
void *bsearch(const void *key, const void *base, unsigned n, unsigned size, int (*cmp)(const void *, const void *));

struct intset_src {
    int pad;
    int *v;
    unsigned n;
    int pad1[4];
};

struct intset_owner {
    int pad[2];
    unsigned count;
    int pad1[11];
    struct intset set;
    struct {
        struct intset_src *ents;
        unsigned flags;
    } src;
};

void intset_uniq(struct intset *s) __asm__("FUN_08083a80");
int intset_merge(struct intset_owner *o) __asm__("FUN_08083c20");
int intset_key_cmp(int key, const int *b) __asm__("FUN_08083d40");
int intset_has(const struct intset *s, int key) __asm__("FUN_08083d60");

int intset_merge(struct intset_owner *o)
{
    struct intset s;
    unsigned i;
    int *d;

    if (!(o->src.flags & 1))
        return 0;
    for (s.n = i = 0; i < o->count; i++)
        s.n += o->src.ents[i].n;
    if (s.n == 0) {
        o->set = (struct intset){ 0, 0 };
        return 0;
    }
    s.v = realloc(o->set.v, s.n * 4);
    if (s.v == 0)
        return 12;
    d = s.v;
    for (i = 0; i < o->count; i++) {
        if (o->src.ents[i].n) {
            memcpy(d, o->src.ents[i].v, o->src.ents[i].n * 4);
            d += o->src.ents[i].n;
        }
    }
    intset_uniq(&s);
    o->set = s;
    o->src.flags &= ~1;
    return 0;
}

int intset_key_cmp(int key, const int *b)
{
    return key - *b;
}

int intset_has(const struct intset *s, int key)
{
    return bsearch((void *)key, s->v, s->n, 4, (int (*)(const void *, const void *))intset_key_cmp) != 0;
}
