/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 free=0x08045e64 _default_media_memory_allocator=0x082c47b4 */
struct mm_filter {
    int pad[5];
    void *aoi;
};

struct mm_graph {
    int pad[2];
    unsigned count;
    void **filters;
};

struct mm_fmt_ops {
    int (*get)(void **out, void *ch, void *arg);
};

struct mm_buf {
    void *ptr;
    struct mm_fmt_ops *ops;
    int arg;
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
        struct mm_buf *buf;
        struct mm_channel *link;
    } c;
};

struct mm_chan_ops {
    struct mm_channel *(*iterate)(struct mm_filter *f, int *iter);
    int (*acquire)(struct mm_channel *ch);
    int (*release)(struct mm_channel *ch);
    int pad[3];
    void (*x24)(struct mm_channel *ch, void *a, void *b);
    void (*x28)(struct mm_channel *ch, void *a, void *b);
};

extern const char str_input[] __asm__("s_082a2194");
extern const char str_output[] __asm__("s_082a21a0");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);
void free(void *p);
int chan_x(struct mm_channel *ch) __asm__("FUN_08085120");
extern struct mm_fmt_ops _default_media_memory_allocator;

void *MmIterateFilters(struct mm_graph *g, unsigned *iter);
struct mm_channel *MmIterateChannels(struct mm_filter *f, int type, int *iter);
int MmAcquireChannel(struct mm_channel *ch);
int MmReleaseChannel(struct mm_channel *ch);
int chan_propagate(struct mm_channel *ch, void *a, void *b) __asm__("FUN_08084fc0");


int chan_propagate(struct mm_channel *ch, void *a, void *b)
{
    struct mm_channel *peer, *c;
    struct mm_chan_ops *ops;
    int iter;
    int r;

    if (ch == 0 || a == 0 || b == 0)
        return 22;
    peer = ch->c.link;
    if (peer == 0)
        return 0xfac;
    ops = AoGetInterface(peer->c.filter->aoi, str_input, 101, 0);
    if (ops == 0)
        return 0xfa0;
    ops->x24(peer, a, b);
    iter = 0;
    while ((c = MmIterateChannels(peer->c.filter, 2, &iter))) {
        if (!(c->flags & 1))
            continue;
        if (c->c.out_flags & 1) {
            r = chan_x(c);
            if (r)
                return r;
        } else {
            ops = AoGetInterface(c->c.filter->aoi, str_output, 101, 0);
            if (ops)
                ops->x28(c, a, b);
            r = chan_propagate(c, a, b);
            if (r)
                return r;
        }
    }
    return 0;
}

int chan_x(struct mm_channel *ch)
{
    struct mm_buf *b;
    struct mm_chan_ops *ops;
    void *v;
    int r;

    if (ch == 0 || (b = ch->c.buf) == 0)
        return 22;
    if (b->ops == 0)
        b->ops = &_default_media_memory_allocator;
    r = ch->c.buf->ops->get(&v, ch, &ch->c.buf->arg);
    if (r)
        return r;
    ops = AoGetInterface(ch->c.filter->aoi, str_output, 101, 0);
    if (ops) {
        ops->x28(ch, ch->c.buf->ops, v);
        return chan_propagate(ch, ch->c.buf->ops, v);
    }
    return 0xfa0;
}
