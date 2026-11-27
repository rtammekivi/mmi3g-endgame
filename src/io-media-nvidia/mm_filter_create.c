/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 */
struct mm_graph {
    int pad[23];
    int err;
};

struct mm_filter {
    int pad[5];
    void *aoi;
    struct mm_graph *graph;
};

struct ao_deconstructor {
    struct mm_filter *(*create)(void *aoi);
    void (*destroy)(struct mm_filter *f);
};

extern const char str_deconstructor[] __asm__("s_082a2184");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);
int ev_graph_add(struct mm_graph *g, struct mm_filter *f) __asm__("FUN_08084680");
int ev_graph_remove(struct mm_graph *g, struct mm_filter *f) __asm__("FUN_08084800");
void ev_iface_release(void *p) __asm__("FUN_08084980");

struct mm_filter *MmCreateFilter(struct mm_graph *g, void *aoi)
{
    struct ao_deconstructor *ops;
    struct mm_filter *f = 0;
    int r, e;

    if (g) {
        if (aoi == 0) {
            g->err = 22;
            goto out;
        }
        ops = AoGetInterface(aoi, str_deconstructor, 100, 0);
        if (ops == 0) {
            e = 0xfa0;
            goto err;
        }
        f = ops->create(aoi);
        if (f == 0) {
            e = 0xfcd;
        err:
            g->err = e;
            goto out;
        }
        f->aoi = aoi;
        f->graph = g;
        r = ev_graph_add(g, f);
        if (r) {
            ops->destroy(f);
            g->err = r;
            f = 0;
        }
    }
out:
    return f;
}

int MmDestroyFilter(struct mm_filter *f)
{
    void *aoi;
    struct ao_deconstructor *ops;

    if (f == 0)
        return 22;
    ev_graph_remove(f->graph, f);
    aoi = f->aoi;
    ops = AoGetInterface(aoi, str_deconstructor, 100, 0);
    if (ops) {
        ops->destroy(f);
        ev_iface_release(aoi);
    }
    return 0;
}
