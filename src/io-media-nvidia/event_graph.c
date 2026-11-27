/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: free=0x08045e64 */
struct intset {
    int *v;
    unsigned n;
};

struct ev_entry {
    int key;
    unsigned n;
    void *v;
    unsigned flags;
};

struct ev_node {
    void *recv;
    struct intset evs;
    void *send;
    int *subs;
    unsigned nsubs;
    void *obj;
};

struct ev_graph {
    int pad[2];
    unsigned count;
    int pad1[9];
    struct ev_entry *events;
    unsigned nevents;
    struct intset set;
    struct ev_node *nodes;
    unsigned flags;
};

struct ev_ids {
    int pad[2];
    int n;
    int *v;
};

void free(void *p);
void intset_free(struct intset *s) __asm__("FUN_08083da0");

void ev_graph_free(struct ev_graph *g) __asm__("FUN_08084220");
int ev_id_index(struct ev_ids *p, int id) __asm__("FUN_080842c0");
int ev_node_index(struct ev_graph *g, void *obj) __asm__("FUN_08084300");

void ev_graph_free(struct ev_graph *g)
{
    unsigned i;

    if (g->nevents) {
        for (i = 0; i < g->nevents; i++)
            if (g->events[i].n)
                free(g->events[i].v);
        free(g->events);
    }
    intset_free(&g->set);
    if (g->count) {
        for (i = 0; i < g->count; i++)
            intset_free(&g->nodes[i].evs);
        free(g->nodes);
    }
}

int ev_id_index(struct ev_ids *p, int id)
{
    int i;

    for (i = 0; i < p->n; i++)
        if (p->v[i] == id)
            return i;
    return -1;
}

int ev_node_index(struct ev_graph *g, void *obj)
{
    int i;

    for (i = 0; i < (int)g->count; i++)
        if (g->nodes[i].obj == obj)
            return i;
    return -1;
}
