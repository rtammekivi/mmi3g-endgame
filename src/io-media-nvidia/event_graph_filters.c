/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: realloc=0x080457d4 free=0x08045e64 memmove=0x080450d8 AoGetInterface=0x08045c84 */
struct intset {
    int *v;
    unsigned n;
};

struct ev_sub {
    void *obj;
    void *src;
    void *ops;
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

struct ev_iface {
    int (*next)(void *ctx, int *val, int *state);
};

struct ev_node {
    struct ev_iface *producer;
    struct intset evs;
    struct ev_iface *listener;
    struct intset subs;
    void *obj;
};

struct mm_filter {
    int pad[5];
    void *aoi;
};

struct ev_graph {
    int type;
    int pad;
    int count;
    struct mm_filter **filters;
    int pad1[8];
    struct ev_entry *events;
    unsigned nevents;
    struct intset set;
    struct ev_node *nodes;
    unsigned flags;
};

extern const char str_producer[] __asm__("s_082a215c");
extern const char str_listener[] __asm__("s_082a2170");

void *realloc(void *p, unsigned n);
void free(void *p);
void *memmove(void *d, const void *s, unsigned n);
void *AoGetInterface(void *aoi, const char *name, int ver, int x);

struct intset *intset_collect(int (*next)(void *ctx, int *val, int *state), void *ctx, struct intset *s) __asm__("FUN_08083b40");
int ev_id_index(struct ev_graph *g, struct mm_filter *f) __asm__("FUN_080842c0");
int ev_node_index(struct ev_graph *g, struct mm_filter *f) __asm__("FUN_08084300");

int ev_graph_add(struct ev_graph *g, struct mm_filter *f) __asm__("FUN_08084680");

int ev_graph_add(struct ev_graph *g, struct mm_filter *f)
{
    int n = g->count;
    void *p;
    struct ev_iface *ifc;

    if ((n & 3) == 0) {
        p = realloc(g->filters, (n + 4) * sizeof *g->filters);
        if (p == 0)
            return 12;
        g->filters = p;
        p = realloc(g->nodes, (n + 4) * sizeof *g->nodes);
        if (p == 0)
            return 12;
        g->nodes = p;
    }
    g->filters[n] = f;
    ifc = AoGetInterface(f->aoi, str_producer, 100, 0);
    g->nodes[n].producer = ifc;
    if (ifc) {
        intset_collect(g->nodes[n].producer->next, f, &g->nodes[n].evs);
        if (g->nodes[n].evs.n)
            g->flags |= 1;
    } else
        g->nodes[n].evs = (struct intset){ 0, 0 };
    if ((g->nodes[n].listener = AoGetInterface(f->aoi, str_listener, 100, 0)))
        intset_collect(g->nodes[n].listener->next, f, &g->nodes[n].subs);
    else
        g->nodes[n].subs = (struct intset){ 0, 0 };
    g->nodes[n].obj = f;
    g->count++;
    return 0;
}

int ev_graph_remove(struct ev_graph *g, struct mm_filter *f) __asm__("FUN_08084800");

int ev_graph_remove(struct ev_graph *g, struct mm_filter *f)
{
    int i, k, n;
    unsigned j, m;
    struct ev_entry *e;
    struct ev_sub *s, *d;

    i = ev_id_index(g, f);
    k = ev_node_index(g, f);
    do {
        do {
            do {
                if (i == -1)
                    return 22;
                if (i < 0)
                    return 0;
            } while (0);
        } while (0);
    } while (0);
    if (k != -1) {
        if (g->nodes[k].evs.n) {
            free(g->nodes[k].evs.v);
            g->flags |= 1;
        }
        if (g->nodes[k].subs.n)
            free(g->nodes[k].subs.v);
    }
    n = g->count;
    if (++i < n) {
        if (k != -1)
            memmove(&g->nodes[k - 1], &g->nodes[k], (n - k) * sizeof *g->nodes);
        memmove(&g->filters[i - 1], &g->filters[i], (g->count - i) * sizeof *g->filters);
    }
    if (--g->count == 0) {
        free(g->nodes);
        g->nodes = 0;
        free(g->filters);
        g->filters = 0;
    }
    for (j = 0, e = g->events; j < g->nevents; e++) {
        j++;
        for (s = d = e->v, m = e->n; m; m--, s++) {
            if (s->obj == f || (!(s->flags & 1) && s->src == f))
                e->n--;
            else {
                if (d != s)
                    *d = *s;
                d++;
            }
        }
    }
    return 0;
}
