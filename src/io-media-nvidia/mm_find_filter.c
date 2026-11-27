/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 AoFindFormats=0x080454e0 AoRelease=0x08045138 AoFindName=0x08045678 AoFindStreams=0x08045354 AoFindMime=0x0804560c AoIterateHoldGet=0x080457f8 */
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

struct mm_buf {
    int pad[12];
    void *reader;
};

struct mm_channel {
    int pad[2];
    int type;
    unsigned flags;
    unsigned mask;
    char pad0[0x43c - 20];
    int pad1[13];
    struct mm_filter *filter;
    int pad3;
    struct mm_buf *buf;
};

struct mm_neg {
    char b[0x460];
};

struct mm_reader_ops {
    int pad;
    void *(*get)(struct mm_filter *f);
};

struct mm_out_ops {
    int pad[3];
    int (*next)(struct mm_channel *ch, struct mm_neg *n, int *iter);
};

struct mm_inspector {
    int (*score)(void *x);
};

extern const char str_output[] __asm__("s_082a21a0");
extern const char str_reader[] __asm__("s_082a2208");
extern const char str_stream_insp[] __asm__("s_082a258c");
extern const char str_format_insp[] __asm__("s_082a25a0");
extern const char str_meta_writer[] __asm__("s_082a25b4");
extern const char str_ext_insp[] __asm__("s_082a25c8");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);
void *AoFindFormats(void *fmt, int *score, int a, int b);
int AoRelease(void *aoi);
void *AoFindName(const char *name, int a, int b);
void *AoFindStreams(void *x, int a, int b, int c);
void *AoFindMime(void *x, int a, int b, int c);
void *AoIterateHoldGet(const char *name, int ver, int *iter, void *ifc);
struct mm_filter *MmCreateFilter(struct mm_graph *g, void *aoi);
int MmDestroyFilter(struct mm_filter *f);
struct mm_channel *MmIterateChannels(struct mm_filter *f, int type, int *iter);
int MmAcquireChannel(struct mm_channel *ch);
int MmReleaseChannel(struct mm_channel *ch);
int MmAttachChannels(struct mm_channel *out, struct mm_channel *in);
struct mm_filter *MmFindStreamsFilter(struct mm_graph *g, void *x);

struct mm_filter *MmFindChannelsFilter(struct mm_graph *g, struct mm_channel *ch)
{
    struct mm_neg neg;
    int score;
    int iter;
    int iter2;
    int best;
    struct mm_out_ops *ops;
    struct mm_reader_ops *rd;
    struct mm_filter *f = 0;
    struct mm_channel *c;
    void *aoi, *best_aoi;
    void *r;
    int e;

    ops = AoGetInterface(ch->filter->aoi, str_output, 101, 0);
    if (ops == 0) {
        g->err = 0xfb5;
        return 0;
    }
    if (ch->flags & 4) {
        if (ch->buf == 0 || (r = ch->buf->reader) == 0) {
            rd = AoGetInterface(ch->filter->aoi, str_reader, 101, 0);
            if (rd == 0) {
                g->err = 0xfb7;
                return 0;
            }
            r = rd->get(ch->filter);
            if (r == 0) {
                g->err = 0xfa1;
                return 0;
            }
        }
        f = MmFindStreamsFilter(g, r);
        if (f == 0)
            return 0;
    } else {
        best = 0;
        iter = 0;
        best_aoi = 0;
        while (ops->next(ch, &neg, &iter) > 0) {
            aoi = AoFindFormats(&neg, &score, 0, 0);
            if (aoi == 0)
                continue;
            if (score > best) {
                if (best_aoi)
                    AoRelease(best_aoi);
                best_aoi = aoi;
                best = score;
            } else
                AoRelease(aoi);
        }
        if (best_aoi == 0) {
            g->err = 0xfcf;
            return 0;
        }
        f = MmCreateFilter(g, best_aoi);
        if (f == 0) {
            AoRelease(best_aoi);
            return 0;
        }
    }
    iter2 = 0;
    e = 0xfa4;
    while ((c = MmIterateChannels(f, 1, &iter2))) {
        if ((c->mask & ch->mask) != ch->mask)
            continue;
        e = MmAcquireChannel(c);
        if (e)
            break;
        e = MmAttachChannels(ch, c);
        if (e == 0)
            return f;
        MmReleaseChannel(c);
    }
    g->err = e;
    MmDestroyFilter(f);
    return 0;
}

struct mm_filter *MmTryChannelsFilter(struct mm_graph *g, struct mm_channel *ch, const char *name, int prio)
{
    struct mm_neg neg;
    int iter;
    int iter2;
    int best;
    struct mm_out_ops *ops;
    struct mm_reader_ops *rd;
    struct mm_inspector *insp;
    struct mm_inspector *sinsp;
    struct mm_filter *f;
    struct mm_channel *c;
    void *aoi;
    void *r;
    int e;

    if (prio < 0) {
        g->err = 22;
        goto fail;
    }
    ops = AoGetInterface(ch->filter->aoi, str_output, 101, 0);
    if (ops == 0) {
        g->err = 0xfb5;
        goto fail;
    }
    aoi = AoFindName(name, 0, 0);
    if (aoi == 0) {
        g->err = 0xfce;
        goto fail;
    }
    best = -1;
    if (ch->flags & 4) {
        if (ch->buf == 0 || (r = ch->buf->reader) == 0) {
            rd = AoGetInterface(ch->filter->aoi, str_reader, 101, 0);
            if (rd == 0 || (r = rd->get(ch->filter)) == 0) {
                e = 0xfa1;
                goto check;
            }
        }
        sinsp = AoGetInterface(aoi, str_stream_insp, 100, 0);
        if (sinsp == 0)
            goto noinsp;
        e = 0xfcf;
        best = sinsp->score(r);
    } else {
        insp = AoGetInterface(aoi, str_format_insp, 100, 0);
        if (insp == 0) {
        noinsp:
            e = 0xfa0;
            goto check;
        }
        iter = 0;
        while (ops->next(ch, &neg, &iter) > 0) {
            int s = insp->score(&neg);
            if (s > best)
                best = s;
        }
        e = 0xfcf;
    }
check:
    if (best < prio) {
        g->err = e;
        AoRelease(aoi);
        goto fail;
    }
    f = MmCreateFilter(g, aoi);
    if (f == 0) {
        AoRelease(aoi);
        goto fail;
    }
    iter2 = 0;
    e = 0xfa4;
    while ((c = MmIterateChannels(f, 1, &iter2))) {
        if ((c->mask & ch->mask) != ch->mask)
            continue;
        e = MmAcquireChannel(c);
        if (e)
            break;
        e = MmAttachChannels(ch, c);
        if (e == 0)
            return f;
        MmReleaseChannel(c);
    }
    MmDestroyFilter(f);
    g->err = e;
fail:
    return 0;
}

struct mm_filter *MmFindStreamsFilter(struct mm_graph *g, void *x)
{
    void *aoi;
    struct mm_filter *f;

    aoi = AoFindStreams(x, 0, 0, 0);
    if (aoi == 0) {
        g->err = 0xfcf;
        return 0;
    }
    f = MmCreateFilter(g, aoi);
    if (f == 0)
        AoRelease(aoi);
    return f;
}

int MmFindMetadataWriter(void *o, struct mm_filter **pf, void **pi)
{
    struct mm_graph *g = o;
    struct mm_filter *fl = o;
    void *ifc;
    int i;

    if (o == 0) {
    inval:
        return 22;
    }
    if (g->type == 1) {
        for (i = 0; i < g->count; i++) {
            ifc = AoGetInterface(g->filters[i]->aoi, str_meta_writer, 100, 0);
            if (ifc) {
                if (pf)
                    *pf = g->filters[i];
                if (pi)
                    *pi = ifc;
                return 0;
            }
        }
        goto fail;
    } else if (g->type == 2) {
        ifc = AoGetInterface(fl->aoi, str_meta_writer, 100, 0);
        if (ifc == 0)
            goto fail;
        if (pf)
            *pf = fl;
    } else
        goto inval;
found:
    if (pi)
        *pi = ifc;
    return 0;
fail:
    return 0xfa0;
}

struct mm_filter *MmFindExtEncoder(struct mm_graph *g, void *x)
{
    int iter;
    struct mm_inspector *ifc;
    struct mm_filter *f;
    void *aoi, *best_aoi;
    int best;
    int s;

    best = 0;
    iter = 0;
    f = 0;
    best_aoi = 0;
    while ((aoi = AoIterateHoldGet(str_ext_insp, 100, &iter, &ifc))) {
        s = ifc->score(x);
        if (s > best) {
            best_aoi = aoi;
            best = s;
        }
        if (aoi != best_aoi)
            AoRelease(aoi);
    }
    if (best_aoi) {
        f = MmCreateFilter(g, best_aoi);
        if (f == 0)
            AoRelease(best_aoi);
    }
    return f;
}

struct mm_filter *MmFindMimetypesFilter(struct mm_graph *g, void *x)
{
    void *aoi;
    struct mm_filter *f;

    aoi = AoFindMime(x, 0, 0, 0);
    if (aoi == 0)
        return 0;
    f = MmCreateFilter(g, aoi);
    if (f == 0)
        AoRelease(aoi);
    return f;
}

struct mm_filter *MmFindFilter(struct mm_graph *g, const char *name)
{
    void *aoi;
    struct mm_filter *f;

    aoi = AoFindName(name, 0, 0);
    if (aoi == 0) {
        g->err = 0xfce;
        return 0;
    }
    f = MmCreateFilter(g, aoi);
    if (f == 0)
        AoRelease(aoi);
    return f;
}
