/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 calloc=0x08045510 */
struct mm_graph {
    int pad[4];
    void *clock_filter;
    void *clock;
};

struct mm_filter {
    int pad[5];
    void *aoi;
    struct mm_graph *graph;
};

struct mm_fmt {
    int w[10];
};

struct mm_buf {
    int pad[2];
    struct mm_fmt fmt;
    void *reader;
    struct mm_filter *filter;
};

struct mm_channel {
    int pad[2];
    int type;
    unsigned flags;
    char pad0[0x418 - 16];
    struct mm_fmt fmt;
    unsigned in_flags;
    unsigned out_flags;
    int pad2[10];
    struct mm_filter *filter;
    int pad3;
    struct mm_buf *buf;
    struct mm_channel *link;
};

struct mm_neg {
    char b[0x460];
};

struct mm_reader_ops {
    int pad;
    void *(*get)(struct mm_filter *f);
};

struct mm_out_ops {
    int pad[5];
    int (*attach)(struct mm_channel *ch, struct mm_neg *n);
};

struct mm_in_ops {
    int pad[4];
    int (*setup)(struct mm_channel *ch, struct mm_neg *n);
    int (*attach)(struct mm_channel *ch, struct mm_out_ops *o);
};

extern const char str_input[] __asm__("s_082a2194");
extern const char str_output[] __asm__("s_082a21a0");
extern const char str_reader[] __asm__("s_082a2208");
extern const char str_clock[] __asm__("s_082a222c");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);
void *calloc(unsigned n, unsigned size);
struct mm_channel *MmIterateChannels(struct mm_filter *f, int type, int *iter);
int neg_init(struct mm_channel *out, struct mm_out_ops *o, struct mm_channel *in, struct mm_in_ops *i, struct mm_neg *n) __asm__("FUN_08085500");
int neg_buf(struct mm_neg *n, struct mm_buf *b) __asm__("FUN_08085640");
int neg_apply(struct mm_buf *b, struct mm_channel *out, struct mm_channel *in, struct mm_neg *n) __asm__("FUN_08085720");

int MmAttachChannels(struct mm_channel *out, struct mm_channel *in)
{
    struct mm_neg neg;
    int iter;
    struct mm_graph *graph;
    struct mm_out_ops *oops;
    struct mm_in_ops *iops;
    struct mm_channel *c;
    struct mm_reader_ops *rops;
    void *clk;
    int r;

    graph = out->filter->graph;
    if (graph == 0 || out == 0 || in == 0 || out->filter == 0 || in->filter == 0
        || out->filter->aoi == 0 || in->filter->aoi == 0)
        return 22;
    if (out->out_flags & 1) {
        out->buf = calloc(1, sizeof(struct mm_buf));
        if (out->buf == 0)
            return 12;
        out->buf->fmt = out->fmt;
        rops = AoGetInterface(out->filter->aoi, str_reader, 101, 0);
        if (rops) {
            out->buf->reader = rops->get(out->filter);
            out->buf->filter = out->filter;
        }
    } else {
        iter = 0;
        while ((c = MmIterateChannels(out->filter, 1, &iter))) {
            if (c->flags & 1) {
                out->buf = c->buf;
                break;
            }
        }
        if (out->buf == 0)
            return 0xfa9;
    }
    in->buf = out->buf;
    oops = AoGetInterface(out->filter->aoi, str_output, 101, 0);
    iops = AoGetInterface(in->filter->aoi, str_input, 101, 0);
    if (oops == 0 || iops == 0)
        return 0xfa0;
    if (!(in->flags & 32)) {
        r = neg_init(out, oops, in, iops, &neg);
        if (r)
            return r;
        r = neg_buf(&neg, out->buf);
        if (r)
            return r;
        in->buf = out->buf;
        r = neg_apply(out->buf, out, in, &neg);
        if (r)
            return r;
        r = iops->setup(in, &neg);
        if (r)
            return r;
        r = oops->attach(out, &neg);
        if (r)
            return r;
    }
    r = iops->attach(in, oops);
    if (r)
        return r;
    if (graph->clock_filter == 0) {
        clk = AoGetInterface(in->filter->aoi, str_clock, 101, 0);
        if (clk) {
            graph->clock_filter = in->filter;
            graph->clock = clk;
        }
    }
    in->link = out;
    out->link = in;
    return 0;
}
