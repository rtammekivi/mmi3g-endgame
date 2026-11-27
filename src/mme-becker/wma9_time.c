#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

struct wmt_priv {
    char pad[8];
    pthread_mutex_t m8;
    char pad1[0x20 - 0x10];
    int f20;
    char pad2[0x5c - 0x24];
    unsigned rate;
    int offset;
    char pad3[0x68 - 0x64];
    int f68;
    int align;
    char pad4[0x8c - 0x70];
    void *pool;
    char pad5[0x190 - 0x90];
    int f190;
    int pad194;
    int64_t f198;
    int64_t t1a0;
};

struct wmt_obj;

struct wmt_pad {
    int type;
    char *name;
    int f8;
    unsigned flags;
    char pad[0x458 - 0x10];
    unsigned f458;
    char pad2[0x470 - 0x45c];
    struct wmt_obj *filter;
};

struct wmt_obj {
    int type;
    char *name;
    struct wmt_pad *pad;
    struct wmt_pad *pad2;
    struct wmt_priv *priv;
    int f14;
    void *graph;
};

struct wmt_sink {
    int pad[2];
    int (*query)(int id, int *size, int *count);
};

struct wmt_clock_ops {
    char pad[0x10];
    int64_t (*now)(void *clk, int x);
};

int MmfAllocateMraPool(void **pool, int size, int count);
int MmfGetGraphClock(void *graph, void **clk, struct wmt_clock_ops **ops);

int wma9_pad_connect(struct wmt_pad *p, struct wmt_sink *sink, int id)
{
    int size;
    int count;
    int n;
    int rc;

    if (p == NULL || p->filter == NULL || sink == NULL || id == 0)
        return 22;
    if ((p->flags & 1) == 0)
        return 0xfae;
    if ((p->flags & 8) == 0)
        return 0xfb1;
    n = p->filter->priv->align;
    if (n == 0)
        return 22;
    rc = sink->query(id, &size, &count);
    if (rc == 0)
        rc = MmfAllocateMraPool(&p->filter->priv->pool, size + 1, count / n + 50);
    return rc;
}

int wma9_parser_offset_to_time(struct wmt_obj *o, int64_t off, int64_t *t)
{
    struct wmt_priv *p;

    if (o == NULL || t == NULL)
        return 22;
    p = o->priv;
    if (p->rate != 0) {
        *t = (off - p->offset) * 8000000 / p->rate;
        return 0;
    }
    return 0xfbd;
}

int wma9_parser_time_to_offset(struct wmt_obj *o, int64_t t, int64_t *off)
{
    if (o == NULL || off == NULL)
        return 22;
    if (o->priv->rate != 0 && o->priv->align != 0) {
        *off = t * o->priv->rate / 8000000;
        *off -= *off % o->priv->align;
        *off += o->priv->offset;
        if (o->priv->f68 == 0) {
            o->priv->f198 = *off;
            wma9_parser_offset_to_time(o, o->priv->f198, &o->priv->t1a0);
            if (o->pad2->f458 & 1)
                *off = -1;
            else
                *off = 0;
        }
        return 0;
    }
    return 0xfbe;
}

int wma9_parser_get_state(void)
{
    return 2;
}

int wma9_parser_flush(struct wmt_obj *o)
{
    if (o != NULL) {
        pthread_mutex_lock(&o->priv->m8);
        if (o->priv->f68 == 0)
            o->priv->f190 = 1;
        o->priv->f20 = 0;
        pthread_mutex_unlock(&o->priv->m8);
    }
    return 0;
}

int wma9_parser_get_time(struct wmt_obj *o, int64_t *off, int64_t *t)
{
    void *clk;
    struct wmt_clock_ops *ops;
    int rc;

    if ((rc = MmfGetGraphClock(o->graph, &clk, &ops)) == 0) {
        *t = ops->now(clk, 0);
        if ((rc = wma9_parser_time_to_offset(o, *t, off)) == 0)
            rc = wma9_parser_offset_to_time(o, *off, t);
    }
    return rc;
}

int wma9_parser_get_flags(void)
{
    return 8;
}
