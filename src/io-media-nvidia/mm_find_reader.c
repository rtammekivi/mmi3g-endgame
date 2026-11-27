/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 AoRelease=0x08045138 AoFindName=0x08045678 calloc=0x08045510 free=0x08045e64 MmCreateFilter=0x08084bc0 MmIterateChannels=0x08084d20 MmAcquireChannel=0x08084da0 */
struct mm_graph {
    int type;
    int pad;
    int count;
    struct mm_filter **filters;
    int pad1[19];
    int err;
};

struct mm_filter {
    int type;
    int pad[4];
    void *aoi;
    struct mm_graph *graph;
};

struct mm_channel {
    int pad[3];
    unsigned flags;
    unsigned mask;
};

struct mm_reader_ops {
    void (*set)(struct mm_filter *f, void *x);
};

struct mm_writer_ops {
    int (*set)(struct mm_filter *f, void *x);
};

struct mm_clock {
    int pad[4];
    void *p;
    int pad1[2];
};

extern const char str_reader[] __asm__("s_082a2208");
extern const char str_stream_reader[] __asm__("s_082a260c");
extern const char str_meta_reader[] __asm__("s_082a261c");
extern const char str_writer[] __asm__("s_082a2630");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);
int AoRelease(void *aoi);
void *AoFindName(const char *name, const char *ifc, int ver);
void *calloc(unsigned n, unsigned s);
void free(void *p);
struct mm_filter *MmCreateFilter(struct mm_graph *g, void *aoi);
struct mm_channel *MmIterateChannels(struct mm_filter *f, int type, int *iter);
int MmAcquireChannel(struct mm_channel *ch);

struct mm_filter *MmFindMediaReader(struct mm_graph *g, void *x)
{
    void *aoi;
    struct mm_reader_ops *ops;
    struct mm_filter *f;

    aoi = AoFindName(str_stream_reader, str_reader, 101);
    if (aoi == 0)
        return 0;
    ops = AoGetInterface(aoi, str_reader, 101, 0);
    if (ops == 0) {
        AoRelease(aoi);
        return 0;
    }
    f = MmCreateFilter(g, aoi);
    if (f)
        ops->set(f, x);
    else
        AoRelease(aoi);
    return f;
}

int MmFindMetadataReader(void *o, struct mm_filter **pf, void **pi)
{
    struct mm_graph *g = o;
    struct mm_filter *fl = o;
    void *ifc;
    int i;

    if (o == 0) {
    bad:
        return 22;
    }
    if (g->type == 1) {
        for (i = 0; i < g->count; i++) {
            ifc = AoGetInterface(g->filters[i]->aoi, str_meta_reader, 100, 0);
            if (ifc) {
                if (pf)
                    *pf = g->filters[i];
                if (pi)
                    *pi = ifc;
                return 0;
            }
        }
        goto nf;
    } else if (g->type == 2) {
        ifc = AoGetInterface(fl->aoi, str_meta_reader, 100, 0);
        if (ifc == 0)
            goto nf;
        if (pf)
            *pf = fl;
        if (pi)
            *pi = ifc;
        return 0;
    } else
        goto bad;
nf:
    return 0xfa0;
}

struct mm_channel *MmAcquireOutputChannel(struct mm_filter *f, unsigned mask)
{
    int iter;
    struct mm_channel *ch;
    int e;

    iter = 0;
    e = 0xfa4;
    while ((ch = MmIterateChannels(f, 2, &iter))) {
        if (ch->flags & 1)
            continue;
        if (!(ch->flags & 32) && ch->mask != mask)
            continue;
        e = MmAcquireChannel(ch);
        if (e == 0)
            return ch;
    }
    f->graph->err = e;
    return 0;
}

struct mm_channel *MmAcquireInputChannel(struct mm_filter *f, unsigned mask)
{
    int iter;
    struct mm_channel *ch;
    int e;

    iter = 0;
    e = 0xfa4;
    while ((ch = MmIterateChannels(f, 1, &iter))) {
        if (ch->flags & 1)
            continue;
        if (!(ch->flags & 32) && (ch->mask & mask) != mask)
            continue;
        e = MmAcquireChannel(ch);
        if (e == 0)
            return ch;
    }
    f->graph->err = e;
    return 0;
}

int MmSetOutputStream(struct mm_filter *f, void *x)
{
    struct mm_writer_ops *ops;

    ops = AoGetInterface(f->aoi, str_writer, 100, 0);
    if (ops == 0)
        return 0xfb6;
    return ops->set(f, x);
}

struct mm_clock *clock_create(void *arg) __asm__("FUN_08087be0");
int clock_release(struct mm_clock *c) __asm__("FUN_08087c40");
int clock_nop(void *c) __asm__("FUN_08087c80");

struct mm_clock *clock_create(void *arg)
{
    struct mm_clock *c;

    c = calloc(1, sizeof(*c));
    if (c) {
        if ((c->p = calloc(1, 8)) == 0) {
            free(c);
            c = 0;
        }
    }
    return c;
}

int clock_release(struct mm_clock *c)
{
    if (c) {
        free(c->p);
        free(c);
    }
    return 0;
}

int clock_nop(void *c)
{
    return 0;
}
