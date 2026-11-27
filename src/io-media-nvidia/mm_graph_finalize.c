/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_cond_signal=0x08045024 pthread_mutex_unlock=0x08045a5c AoLog=0x080453f0 AoGetInterface=0x08045c84 MmEventSubscribe=0x080843e0 MmIterateChannels=0x08084d20 */
struct mm_filter {
    int pad[5];
    void *aoi;
};

struct mm_channel {
    int pad[3];
    unsigned flags;
    char pad1[0x444 - 16];
    unsigned out_flags;
};

struct mm_clock_ops {
    void *(*create)(void *arg);
    void (*release)(void *clk);
};

struct mm_graph {
    int type;
    char *name;
    int count;
    struct mm_filter **filters;
    void *clock;
    const struct mm_clock_ops *own_clock;
    const struct mm_clock_ops *clock_ops;
    int pad[11];
    char mutex[8];
    char cond[8];
};

extern const struct mm_clock_ops default_clock __asm__("d_082c4794");
extern const struct mm_clock_ops default_clock_ops __asm__("d_082c479c");
extern const char str_subscribe_err[] __asm__("s_082a21ac");
extern const char str_mediareader[] __asm__("s_082a2208");

int pthread_mutex_lock(void *m);
int pthread_cond_signal(void *c);
int pthread_mutex_unlock(void *m);
void AoLog(int level, const char *fmt, ...);
void *AoGetInterface(void *aoi, const char *name, int ver, int x);
int MmEventSubscribe(struct mm_graph *o, int ev, void (*fn)(void *obj, int ev, void *data, unsigned size, void *arg), void *arg);
struct mm_channel *MmIterateChannels(struct mm_filter *f, int type, int *iter);
int graph_sort_filters(struct mm_filter **filters, unsigned n) __asm__("FUN_080851e0");
int chan_x(struct mm_channel *ch) __asm__("FUN_08085120");
int graph_prepare(struct mm_graph *g) __asm__("FUN_08083f20");
void graph_state_done(void *obj, int ev, void *data, unsigned size, void *arg) __asm__("FUN_08085340");

void graph_state_done(void *obj, int ev, void *data, unsigned size, void *arg)
{
    struct mm_graph *g = arg;

    pthread_mutex_lock(g->mutex);
    pthread_cond_signal(g->cond);
    pthread_mutex_unlock(g->mutex);
}

int MmFinalizeGraph(struct mm_graph *g)
{
    int i;
    int any = 0;
    int r;
    struct mm_filter *f;
    struct mm_channel *ch;
    int iter;

    if (g == 0)
        return 22;
    r = MmEventSubscribe(g, 2, graph_state_done, g);
    if (r)
        AoLog(3, str_subscribe_err, r);
    {
        int e = graph_sort_filters(g->filters, g->count);
        if (e)
            return e;
    }
    for (i = 0; i < g->count; i++) {
        f = g->filters[i];
        if (AoGetInterface(f->aoi, str_mediareader, 101, 0) == 0)
            continue;
        iter = 0;
        while ((ch = MmIterateChannels(f, 2, &iter))) {
            if ((ch->flags & 1) && (ch->out_flags & 1)) {
                any = 1;
                r = chan_x(ch);
                if (r)
                    return r;
            }
        }
    }
    if (g->own_clock)
        g->own_clock->release(g->clock);
    if (g->clock == 0) {
        g->clock = default_clock.create(0);
        g->clock_ops = &default_clock_ops;
        default_clock_ops.release(g->clock);
    }
    r = graph_prepare(g);
    if (r)
        return r;
    r = 0xfc2;
    if (any)
        r = 0;
    return r;
}
