/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
struct mm_filter {
    int pad[5];
    void *aoi;
};

struct mm_graph {
    int pad[2];
    int count;
    struct mm_filter **filters;
    int pad1[3];
    int state;
    int pad2[10];
    char mutex[8];
};

struct mm_channel {
    int pad[2];
    int type;
    unsigned flags;
    char pad1[0x43c - 16];
    struct {
        int pad;
        unsigned in_flags;
        unsigned out_flags;
        int pad1[10];
        struct mm_filter *filter;
        int pad2;
        void *buf;
        struct mm_channel *link;
    } c;
};

struct mm_trick_ops {
    unsigned (*caps)(struct mm_filter *f);
    int pad[2];
    int (*apply)(struct mm_filter *f);
};

struct mm_control_ops {
    int pad;
    int (*stop)(struct mm_filter *f);
};

struct mm_flush_ops {
    int (*flush)(struct mm_filter *f);
};

extern const char str_trickplay[] __asm__("s_082a2238");
extern const char str_control[] __asm__("s_082a2248");
extern const char str_flush[] __asm__("s_082a2258");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int MmReleaseChannel(struct mm_channel *ch);
int MmStatus(struct mm_graph *g);
void graph_wait(struct mm_graph *g) __asm__("FUN_080839a0");
int graph_caps(struct mm_graph *g, unsigned *caps) __asm__("FUN_08086620");
int graph_trickplay(struct mm_graph *g) __asm__("FUN_08085ae0");
int graph_stop(struct mm_graph *g) __asm__("FUN_08085b80");

int MmDetachChannel(struct mm_channel *ch)
{
    struct mm_channel *peer = ch->c.link;

    if (ch->flags & 1)
        MmReleaseChannel(ch);
    if (peer->flags & 1)
        MmReleaseChannel(peer);
    ch->c.link = 0;
    peer->c.link = 0;
    return 0;
}

int graph_trickplay(struct mm_graph *g)
{
    unsigned caps;
    struct mm_trick_ops *ops;
    int i;
    int r;

    r = graph_caps(g, &caps);
    if (r)
        return r;
    caps |= 2;
    r = 0xfa0;
    for (i = 0; i < g->count; i++) {
        ops = AoGetInterface(g->filters[i]->aoi, str_trickplay, 100, 0);
        if (ops) {
            unsigned c = ops->caps(g->filters[i]);
            if ((caps & c) == c) {
                r = ops->apply(g->filters[i]);
                if (r)
                    break;
            }
        }
    }
    return r;
}

int graph_stop(struct mm_graph *g)
{
    int r = 0, err = 0;
    void *m;
    int i;

    if (g->state != 16) {
        m = g->mutex;
        for (i = g->count - 1; i >= 0; i--) {
            struct mm_control_ops *ops = AoGetInterface(g->filters[i]->aoi, str_control, 101, 0);
            if (ops) {
                r = ops->stop(g->filters[i]);
                if (r == 0xfc9)
                    err = r;
            }
        }
        pthread_mutex_lock(m);
        while (MmStatus(g) != 16)
            graph_wait(g);
        pthread_mutex_unlock(m);
        for (i = g->count - 1; i >= 0; i--) {
            struct mm_flush_ops *ops = AoGetInterface(g->filters[i]->aoi, str_flush, 100, 0);
            if (ops)
                ops->flush(g->filters[i]);
        }
    }
    if (err)
        return err;
    return r;
}
