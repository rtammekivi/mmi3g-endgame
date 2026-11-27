/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: free=0x08045e64 realloc=0x080457d4 */
struct intset {
    int *v;
    unsigned n;
};

struct ev_entry {
    int key;
    int x4;
    int x8;
    int xc;
};

struct ev_table {
    struct ev_entry *v;
    unsigned n;
};

struct ev_list {
    int pad;
    unsigned n;
    struct ev_entry *v;
};

struct ev_sub {
    char pad[14];
    signed char prio;
};

void free(void *p);
void *realloc(void *p, unsigned n);

void intset_free(struct intset *s) __asm__("FUN_08083da0");
struct ev_entry *ev_find(struct ev_table *t, int key) __asm__("FUN_08083de0");
struct ev_entry *ev_add(struct ev_table *t, int key) __asm__("FUN_08083e20");
struct ev_entry *ev_list_add(struct ev_list *l) __asm__("FUN_08083ea0");
int ev_prio_cmp(const struct ev_sub *a, const struct ev_sub *b) __asm__("FUN_08083f00");

void intset_free(struct intset *s)
{
    if (s->n)
        free(s->v);
}

struct ev_entry *ev_find(struct ev_table *t, int key)
{
    unsigned i;
    struct ev_entry *e = t->v;

    for (i = 0; i < t->n; i++, e++)
        if (e->key == key)
            return e;
    return 0;
}

struct ev_entry *ev_add(struct ev_table *t, int key)
{
    struct ev_entry *e, *v;
    unsigned n;

    e = ev_find(t, key);
    if (e)
        return e;
    if ((t->n & 3) == 0) {
        void *p = realloc(t->v, (t->n + 4) * sizeof *e);
        if (p == 0)
            return 0;
        t->v = p;
    }
    n = t->n;
    v = t->v;
    e = v + n;
    t->n = n + 1;
    *e = (struct ev_entry){ 0, 0, 0, 0 };
    v[n].key = key;
    return e;
}

struct ev_entry *ev_list_add(struct ev_list *l)
{
    struct ev_entry *e;

    if ((l->n & 3) == 0) {
        e = realloc(l->v, (l->n + 4) * sizeof *e);
        if (e == 0)
            return 0;
        l->v = e;
    }
    e = l->v + l->n++;
    *e = (struct ev_entry){ 0, 0, 0, 0 };
    return e;
}

int ev_prio_cmp(const struct ev_sub *a, const struct ev_sub *b)
{
    return b->prio - a->prio;
}
