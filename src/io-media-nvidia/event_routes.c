/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: __stackavail=0x080453d8 qsort=0x0804521c MmEventPost=0x080845c0 */
#define alloca(n) ((((n) + 3) & ~3) < __stackavail() ? __builtin_alloca(n) : 0)

struct intset {
    int *v;
    unsigned n;
};

struct ev_sub {
    void *obj;
    void *src;
    void *ops;
    int pad;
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

struct ev_recv_ops {
    void *x0;
    void (*attach)(void *obj, void *post);
    void (*subscribe)(void *obj, int ev);
};

struct ev_send_ops {
    void *x0;
    void (*targets)(void *obj, int ev, void **objs, unsigned n);
};

struct ev_node {
    struct ev_recv_ops *recv;
    struct intset evs;
    struct ev_send_ops *send;
    int *subs;
    unsigned nsubs;
    void *obj;
};

struct ev_graph {
    int pad[2];
    unsigned count;
    int pad1[9];
    struct ev_table events;
    struct intset set;
    struct ev_node *nodes;
    unsigned flags;
};

unsigned __stackavail(void);
void qsort(void *base, unsigned n, unsigned size, int (*cmp)(const void *, const void *));
int MmEventPost();

int intset_merge(struct ev_graph *g) __asm__("FUN_08083c20");
int intset_has(const struct intset *s, int key) __asm__("FUN_08083d60");
struct ev_entry *ev_find(struct ev_table *t, int key) __asm__("FUN_08083de0");
struct ev_entry *ev_add(struct ev_table *t, int key) __asm__("FUN_08083e20");
struct ev_sub *ev_list_add(struct ev_entry *e) __asm__("FUN_08083ea0");
int ev_prio_cmp() __asm__("FUN_08083f00");

int ev_routes_build(struct ev_graph *g) __asm__("FUN_08083f20");

int ev_routes_build(struct ev_graph *g)
{
    void **buf;
    unsigned i, j, k, m, n;
    int ev;
    struct ev_entry *e;
    struct ev_sub *s, *p;

    buf = alloca(g->count * 4);
    if (buf == 0)
        return 12;
    intset_merge(g);
    for (i = 0; i < g->count; i++) {
        if (g->nodes[i].send == 0)
            continue;
        for (j = 0; j < g->nodes[i].nsubs; j++) {
            unsigned cnt;
            ev = g->nodes[i].subs[j];
            if (!intset_has(&g->set, ev))
                continue;
            cnt = 0;
            for (k = 0; k < g->count; k++) {
                if (k == i)
                    continue;
                if (!intset_has(&g->nodes[k].evs, ev))
                    continue;
                buf[cnt++] = g->nodes[k].obj;
                e = ev_add(&g->events, ev);
                if (e == 0)
                    return 12;
                s = ev_list_add(e);
                if (s == 0)
                    return 12;
                s->obj = g->nodes[k].obj;
                s->src = g->nodes[i].obj;
                s->ops = g->nodes[i].send;
            }
            if (cnt && g->nodes[i].send->targets)
                g->nodes[i].send->targets(g->nodes[i].obj, ev, buf, cnt);
        }
    }
    for (i = 0; i < g->count; i++) {
        int first;
        if (g->nodes[i].recv == 0)
            continue;
        first = 1;
        for (n = 0; n < g->nodes[i].evs.n; n++) {
            ev = g->nodes[i].evs.v[n];
            e = ev_find(&g->events, ev);
            if (e == 0)
                continue;
            for (m = 0, p = e->v; m < e->n; m++, p++) {
                if (p->obj == g || p->obj == g->nodes[i].obj) {
                    if (first) {
                        g->nodes[i].recv->attach(g->nodes[i].obj, MmEventPost);
                        first = 0;
                    }
                    if (g->nodes[i].recv->subscribe)
                        g->nodes[i].recv->subscribe(g->nodes[i].obj, ev);
                    break;
                }
            }
        }
    }
    for (i = 0, e = g->events.v; i < g->events.n; i++, e++) {
        if (e->flags & 1) {
            qsort(e->v, e->n, 16, ev_prio_cmp);
            e->flags &= ~1;
        }
    }
    return 0;
}
