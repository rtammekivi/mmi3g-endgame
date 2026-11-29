/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 free=0x08045e64 */
struct mm_filter {
    int pad[5];
    void *aoi;
};

struct mm_graph {
    int pad[2];
    unsigned count;
    void **filters;
};

struct mm_buf_ops {
    void *x0;
    void (*free)(void *p);
};

struct mm_buf {
    void *ptr;
    struct mm_buf_ops *ops;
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

void *MmIterateFilters(struct mm_graph *g, unsigned *iter);
struct mm_channel *MmIterateChannels(struct mm_filter *f, int type, int *iter);
int MmAcquireChannel(struct mm_channel *ch);
int MmReleaseChannel(struct mm_channel *ch);
int chan_propagate(struct mm_channel *ch, void *a, void *b) __asm__("FUN_08084fc0");


void *MmIterateFilters(struct mm_graph *g, unsigned *iter)
{
    if (*iter < g->count)
        return g->filters[(*iter)++];
    return 0;
}

struct mm_channel *MmIterateChannels(struct mm_filter *f, int type, int *iter)
{
    struct mm_chan_ops *ops;

    if (type == 1) {
        ops = AoGetInterface(f->aoi, str_input, 101, 0);
        if (ops)
            return ops->iterate(f, iter);
    } else if (type == 2) {
        ops = AoGetInterface(f->aoi, str_output, 101, 0);
        if (ops)
            return ops->iterate(f, iter);
    }
    return 0;
}
