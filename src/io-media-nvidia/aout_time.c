/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
struct priv {
    char pad0[24];
    int mutex[2];
    char pad1[92 - 32];
    int chunk;
    int rate;
    int off;
    char pad2[120 - 104];
    int pos;
    int pos_valid;
    char pad3[0x94 - 128];
    char sink[4];
};

struct filter {
    char pad0[16];
    struct priv *priv;
    char pad1[24 - 20];
    void *graph;
};

struct chan {
    char pad0[12];
    unsigned flags;
    char pad1[0x470 - 16];
    struct filter *filter;
};

struct src_ops {
    int f0;
    int f4;
    int (*info)(void *, int *, int *);
};

struct clk_ops {
    char pad[16];
    long long (*now)(void *, int);
};

int pthread_mutex_lock(void *);
int pthread_mutex_unlock(void *);
int FUN_08095f00(void *, int, int) __asm__("FUN_08095f00");
int FUN_080959a0(void *, void **, struct clk_ops **) __asm__("FUN_080959a0");

int FUN_08094ac0(struct chan *ch, struct src_ops *ops, void *src)
{
    struct filter *f;
    int a, b;
    int err;

    if (!ch || !(f = ch->filter) || !ops || !src)
        return 22;
    if (!(ch->flags & 1))
        return 0xfae;
    if (!(ch->flags & 8))
        return 0xfb1;
    if (!f->priv->chunk)
        return 22;
    err = ops->info(src, &a, &b);
    if (err)
        return err;
    return FUN_08095f00(ch->filter->priv->sink, a + 1, b / 24 + 50);
}

int FUN_08094b80(struct filter *f, long long t, long long *out)
{
    long long q;
    int rate = f->priv->rate;

    if (rate && f->priv->chunk) {
        q = t * rate / 8000;
        *out = q;
        { long long c = f->priv->chunk; *out -= q - q / c * c; }
        *out += f->priv->off;
        return 0;
    }
    return 0xfbe;
}

int FUN_08094c80(struct filter *f, long long t, long long *out)
{
    struct priv *p = f->priv;

    if (p->rate) {
        *out = (t - p->off) * 8000 / p->rate;
        return 0;
    }
    return 0xfbd;
}

int FUN_08094d00(void)
{
    return 2;
}

int FUN_08094d20(struct filter *f, int a, long long b, long long pos)
{
    pthread_mutex_lock(&f->priv->mutex);
    f->priv->pos = (int)pos - f->priv->off;
    f->priv->pos_valid = 1;
    pthread_mutex_unlock(&f->priv->mutex);
    return 0;
}

int FUN_08094d80(struct filter *f, long long *media, long long *clk)
{
    void *h;
    struct clk_ops *ops;
    long long now;
    int err;

    err = FUN_080959a0(f->graph, &h, &ops);
    if (err)
        return err;
    now = ops->now(h, 0);
    *clk = now;
    err = FUN_08094b80(f, now, media);
    if (err)
        return err;
    return FUN_08094c80(f, *media, clk);
}

int FUN_08094e00(void)
{
    return 8;
}
