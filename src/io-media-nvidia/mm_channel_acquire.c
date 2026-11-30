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


int MmAcquireChannel(struct mm_channel *ch)
{
    struct mm_chan_ops *ops;

    if (ch->type == 1) {
        ops = AoGetInterface(ch->c.filter->aoi, str_input, 101, 0);
        if (ops == 0)
            return 0xfb4;
    } else if (ch->type == 2) {
        ops = AoGetInterface(ch->c.filter->aoi, str_output, 101, 0);
        if (ops == 0)
            return 0xfb5;
    } else
        goto bad;
    return ops->acquire(ch);
bad:
    return 0xfb2;
}

int MmReleaseChannel(struct mm_channel *ch)
{
    struct mm_chan_ops *ops;
    struct mm_buf *b;
    int r;

    if (ch == 0)
        return 22;
    if (ch->type == 1) {
        ops = AoGetInterface(ch->c.filter->aoi, str_input, 101, 0);
        if (ops == 0)
            return 0xfb4;
        r = ops->release(ch);
        if (ch->c.in_flags & 9) {
            b = ch->c.buf;
            if (b && b->ops && b->ptr)
                b->ops->free(b->ptr);
            ch->c.buf->ops = 0;
            ch->c.buf->ptr = 0;
            if (ch->c.in_flags & 1)
                free(ch->c.buf);
        }
        return r;
    } else if (ch->type == 2) {
        ops = AoGetInterface(ch->c.filter->aoi, str_output, 101, 0);
        if (ops == 0)
            return 0xfb5;
        r = ops->release(ch);
        if (ch->c.out_flags & 9) {
            b = ch->c.buf;
            if (b && b->ops && b->ptr) {
                b->ops->free(b->ptr);
                ch->c.buf->ops = 0;
                ch->c.buf->ptr = 0;
            }
            if (ch->c.out_flags & 1)
                free(ch->c.buf);
        }
        return r;
    }
    return 0xfb2;
}
