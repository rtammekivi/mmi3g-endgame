#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

struct mt_priv {
    char pad0[0x18];
    pthread_mutex_t m18;
    char pad1[0x5c - 0x20];
    int align;
    int rate;
    int offset;
    char pad2[0x78 - 0x68];
    int pos;
    int seek;
    char pad3[0x94 - 0x80];
    void *pool;
};

struct mt_obj;

struct mt_pad {
    int type;
    char *name;
    int f8;
    unsigned flags;
    char info[0x460];
    struct mt_obj *filter;
};

struct mt_obj {
    int type;
    char *name;
    struct mt_pad *pad2;
    struct mt_pad *pad;
    struct mt_priv *priv;
    int f14;
    void *graph;
};

struct mt_src_ops {
    void *f0;
    void *f4;
    int (*get)(void *h, int *count, int *size);
};

struct mt_clock_ops {
    char pad[0x10];
    int64_t (*now)(void *clk, int x);
};

int MmfAllocateMraPool(void **pool, int count, int size);
int MmfGetGraphClock(void *graph, void **clk, struct mt_clock_ops **ops);

int mpega_pad_alloc_pool(struct mt_pad *p, struct mt_src_ops *ops, void *h)
{
    int count, size;
    int rc;

    if (p == NULL || p->filter == NULL || ops == NULL || h == NULL)
        return 22;
    if (!(p->flags & 1))
        return 0xfae;
    if (!(p->flags & 8))
        return 0xfb1;
    if (p->filter->priv->align == 0)
        return 22;
    if ((rc = ops->get(h, &count, &size)) != 0)
        return rc;
    return MmfAllocateMraPool(&p->filter->priv->pool, count + 1, size / 24 + 50);
}

int mpega_parser_time_to_offset(struct mt_obj *o, int64_t t, int64_t *off)
{
    struct mt_priv *p = o->priv;

    if (p->rate != 0 && p->align != 0) {
        *off = t * p->rate / 8000;
        *off -= *off % o->priv->align;
        *off += o->priv->offset;
        return 0;
    }
    return 0xfbe;
}

int mpega_parser_offset_to_time(struct mt_obj *o, int64_t off, int64_t *t)
{
    struct mt_priv *p = o->priv;

    if (p->rate != 0) {
        *t = (off - p->offset) * 8000 / p->rate;
        return 0;
    }
    return 0xfbd;
}

int mpega_parser_get_caps(void)
{
    return 2;
}

int mpega_parser_set_position(struct mt_obj *o, int64_t a, int64_t pos)
{
    pthread_mutex_lock(&o->priv->m18);
    o->priv->pos = pos - o->priv->offset;
    o->priv->seek = 1;
    pthread_mutex_unlock(&o->priv->m18);
    return 0;
}

int mpega_parser_get_time(struct mt_obj *o, int64_t *off, int64_t *t)
{
    void *clk;
    struct mt_clock_ops *ops;
    int rc;

    if ((rc = MmfGetGraphClock(o->graph, &clk, &ops)) == 0) {
        *t = ops->now(clk, 0);
        if ((rc = mpega_parser_time_to_offset(o, *t, off)) == 0)
            rc = mpega_parser_offset_to_time(o, *off, t);
    }
    return rc;
}

int mpega_parser_get_flags(void)
{
    return 8;
}
