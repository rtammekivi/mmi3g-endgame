#include <stdlib.h>
#include <stdint.h>

struct wt_priv {
    int rate;
    int offset;
    int pos;
    char pad[0x28 - 0xc];
    int align;
    char pad2[0x74 - 0x2c];
    void *mra;
    char pad3[0x80 - 0x78];
    void *pool;
    char pad4[0x98 - 0x84];
    int64_t scale;
};

struct wt_obj {
    int type;
    char *name;
    void *pad2;
    void *pad;
    struct wt_priv *priv;
    int f14;
    void *graph;
};

struct wt_clock_ops {
    char pad[0x10];
    int64_t (*now)(void *clk, int x);
};

int MmfReleaseMra(void *mra, void *pool);
int MmfGetGraphClock(void *graph, void **clk, struct wt_clock_ops **ops);

int wav_parser_release(struct wt_obj *o)
{
    if (o->priv->mra != NULL)
        MmfReleaseMra(o->priv->mra, o->priv->pool);
    o->priv->mra = NULL;
    return 0;
}

int wav_parser_time_to_offset(struct wt_obj *o, int64_t t, int64_t *off)
{
    struct wt_priv *p = o->priv;

    if (p->scale != 0 && p->align != 0) {
        *off = t * p->rate / p->scale;
        *off -= *off % o->priv->align;
        *off += o->priv->offset;
        return 0;
    }
    return 0xfbe;
}

int wav_parser_offset_to_time(struct wt_obj *o, int64_t off, int64_t *t)
{
    struct wt_priv *p = o->priv;

    if (p->scale != 0 && p->rate != 0) {
        *t = (off - p->offset) * p->scale / p->rate;
        return 0;
    }
    return 0xfbd;
}

int wav_parser_get_time(struct wt_obj *o, int64_t *off, int64_t *t)
{
    void *clk;
    struct wt_clock_ops *ops;
    int rc;

    if ((rc = MmfGetGraphClock(o->graph, &clk, &ops)) == 0) {
        *t = ops->now(clk, 0);
        if ((rc = wav_parser_time_to_offset(o, *t, off)) == 0)
            rc = wav_parser_offset_to_time(o, *off, t);
    }
    return rc;
}

int wav_parser_get_flags(void)
{
    return 8;
}
