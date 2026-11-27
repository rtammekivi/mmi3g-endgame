/* asmtree-cflags: -gcc=2.95 -O2 */
struct intset {
    int *v;
    unsigned n;
};

struct ev_ops {
    void *x0;
    void *x4;
    void (*post)(void *obj, void *src, int ev, void *data, unsigned size);
};

struct ev_sub {
    void *obj;
    union {
        void (*fn)(void *obj, int ev, void *data, unsigned size, void *arg);
        void *src;
    } u;
    union {
        void *arg;
        struct ev_ops *ops;
    } v;
    unsigned short flags;
    signed char prio;
    char pad;
};

struct ev_entry {
    int key;
    unsigned n;
    struct ev_sub *v;
    unsigned flags;
};

struct ev_table {
    struct ev_entry *v;
    unsigned n;
};

struct ev_node {
    void *recv;
    struct intset evs;
    void *send;
    int *subs;
    unsigned nsubs;
    void *obj;
};

struct mm_obj {
    int type;
    int pad[5];
    struct ev_graph *graph;
};

struct ev_graph {
    int type;
    int pad;
    unsigned count;
    int pad1[9];
    struct ev_table events;
    struct intset set;
    struct ev_node *nodes;
    unsigned flags;
};

union ev_key {
    void (*fn)(void *obj, int ev, void *data, unsigned size, void *arg);
    void *src;
};

int intset_merge(struct ev_graph *g) __asm__("FUN_08083c20");
int intset_has(const struct intset *s, int key) __asm__("FUN_08083d60");
struct ev_entry *ev_find(struct ev_table *t, int key) __asm__("FUN_08083de0");
struct ev_entry *ev_add(struct ev_table *t, int key) __asm__("FUN_08083e20");
struct ev_sub *ev_list_add(struct ev_entry *e) __asm__("FUN_08083ea0");
int ev_node_index(struct ev_graph *g, void *obj) __asm__("FUN_08084300");

struct ev_graph *MmFindGraph(struct mm_obj *o);

int MmEventList(struct mm_obj *o, int *ev, unsigned *iter)
{
    struct ev_graph *g;
    struct intset *set;
    int i;

    if (o->type == 1) {
        g = (struct ev_graph *)o;
        if (*iter == 0 && intset_merge(g))
            return -1;
        set = &g->set;
    } else if (o->type == 2) {
        g = o->graph;
        i = ev_node_index(g, o);
        if (i == -1)
            return -1;
        set = &g->nodes[i].evs;
    } else
        return -1;
    if (*iter >= set->n)
        return -1;
    *ev = set->v[(*iter)++];
    return 0;
}

int MmEventSubscribe(struct mm_obj *o, int ev, void (*fn)(void *obj, int ev, void *data, unsigned size, void *arg), void *arg)
{
    struct ev_graph *g;
    struct intset *set;
    struct ev_entry *e;
    struct ev_sub *s;
    int i, r;

    if (o->type == 1) {
        g = (struct ev_graph *)o;
        r = intset_merge(g);
        if (r)
            return r;
        set = &g->set;
    } else if (o->type == 2) {
        g = o->graph;
        i = ev_node_index(g, o);
        if (i == -1)
            return 22;
        set = &g->nodes[i].evs;
    } else
        return 22;
    if (!intset_has(set, ev))
        return 48;
    e = ev_add(&g->events, ev);
    if (e == 0)
        return 12;
    s = ev_list_add(e);
    if (s == 0)
        return 12;
    s->obj = o;
    s->flags |= 1;
    s->u.fn = fn;
    s->v.arg = arg;
    return 0;
}

struct ev_graph *MmFindGraph(struct mm_obj *o)
{
    if (o->type == 1)
        return (struct ev_graph *)o;
    if (o->type == 2)
        return o->graph;
    return 0;
}

int MmEventSubscriptionSetPriority(struct mm_obj *o, union ev_key *key, int ev, signed char prio)
{
    struct ev_entry *e;
    struct ev_sub *s;
    unsigned i;

    e = ev_find(&MmFindGraph(o)->events, ev);
    if (e) {
        for (i = 0, s = e->v; i < e->n; i++, s++) {
            if (s->obj != o)
                continue;
            if ((s->flags & 1) && s->u.fn == key->fn)
                goto found;
            if (s->u.src == key->src)
                goto found;
            continue;
        found:
            if (s->prio != prio) {
                s->prio = prio;
                e->flags |= 1;
            }
            return 0;
        }
    }
    return 2;
}

void MmEventPost(struct mm_obj *o, int ev, void *data, unsigned size)
{
    struct ev_graph *g = o->graph;
    struct ev_entry *e;
    struct ev_sub *s;
    unsigned i;

    e = ev_find(&g->events, ev);
    if (e == 0)
        return;
    for (i = 0, s = e->v; i < e->n; i++, s++) {
        if (s->obj == g || s->obj == o) {
            if (s->flags & 1)
                s->u.fn(o, ev, data, size, s->v.arg);
            else
                s->v.ops->post(o, s->u.src, ev, data, size);
        }
    }
}
