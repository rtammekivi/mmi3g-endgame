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

int wav_parser_set_position(struct wt_obj *o, int64_t t)
{
    int n;
    int align;

    n = t * o->priv->rate / o->priv->scale;
    align = o->priv->align;
    if (n != n / align * align)
        n += align - n % align;
    o->priv->pos = n;
    return 0;
}
