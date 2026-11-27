/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: realloc=0x080457d4 free=0x08045e64 AoGetInterface=0x08045c84 */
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
void *AoGetInterface(void *aoi, const char *name, int ver, int x);

struct intset *intset_collect(int (*next)(void *ctx, int *val, int *state), void *ctx, struct intset *s) __asm__("FUN_08083b40");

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
