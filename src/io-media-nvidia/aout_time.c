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

struct dev {
    char pad0[8];
    int state;
    char pad1[16 - 12];
    struct pos *pos;
};

struct pos {
    int zero;
    int start;
    long long clk;
    int len;
};

struct apriv {
    char pad0[16];
    int mutex[2];
    char pad1[32 - 24];
    void *hw;
    struct dev *dev;
    int len;
    int lat;
    long long len_t;
    long long lat_t;
    char pad2[88 - 64];
    int flags;
    int chunk;
    int rate;
    int off;
    char pad3[108 - 104];
    int nbuf;
    int limit;
    char pad4[168 - 116];
    int bits;
    int extra;
};

struct afilter {
    char pad0[16];
    struct apriv *priv;
};

int FUN_08095d80(void *, struct dev **) __asm__("FUN_08095d80");
int FUN_08095e80(void *, int) __asm__("FUN_08095e80");

int FUN_08094e20(struct afilter *f, unsigned pct)
{
    long long media, clk;
    int pre = 1;
    int n;
    int err;

    err = FUN_08094d80((struct filter *)f, &media, &clk);
    if (err)
        return err;
    media -= f->priv->off;
    n = f->priv->bits * f->priv->rate / 8 / f->priv->chunk * f->priv->chunk;
    if (n < f->priv->chunk)
        n = f->priv->chunk;
    pthread_mutex_lock(&f->priv->mutex);
    if (f->priv->chunk) {
        if (f->priv->extra)
            pre = 320 / f->priv->chunk + 11;
        f->priv->nbuf = n / f->priv->chunk + pre - 1;
    }
    f->priv->lat = n * pct / 100 - n;
    if ((f->priv->lat = f->priv->lat / f->priv->chunk * f->priv->chunk) <= -n)
        f->priv->lat += f->priv->chunk;
    f->priv->lat -= pre * f->priv->chunk;
    f->priv->lat_t = (long long)f->priv->lat * 8000 / f->priv->rate;
    n += pre * f->priv->chunk;
    f->priv->len = n;
    f->priv->len_t = (long long)n * 8000 / f->priv->rate;
    err = FUN_08095d80(f->priv->hw, &f->priv->dev);
    if (err) {
        pthread_mutex_unlock(&f->priv->mutex);
        return err;
    }
    f->priv->dev->pos->zero = 0;
    f->priv->dev->pos->start = f->priv->off + (int)media;
    f->priv->dev->pos->len = f->priv->len;
    f->priv->dev->pos->clk = clk;
    f->priv->dev->state = 1;
    pthread_mutex_unlock(&f->priv->mutex);
    err = FUN_08095e80(f->priv->hw, 1);
    if (err)
        return err;
    f->priv->flags = 0x200;
    return 0;
}

int FUN_08095060(struct afilter *f, unsigned pct)
{
    long long media, clk;
    int pre = 1;
    int n;
    int err;

    err = FUN_08094d80((struct filter *)f, &media, &clk);
    if (err)
        return err;
    media -= f->priv->off;
    if (f->priv->limit > 0 && media > f->priv->limit) {
        media = f->priv->limit;
        err = FUN_08094c80((struct filter *)f, media, &clk);
        if (err)
            return err;
    }
    n = f->priv->bits * f->priv->rate / 8 / f->priv->chunk * f->priv->chunk;
    if (n < f->priv->chunk)
        n = f->priv->chunk;
    pthread_mutex_lock(&f->priv->mutex);
    if (f->priv->chunk) {
        if (f->priv->extra)
            pre = 320 / f->priv->chunk + 11;
        f->priv->nbuf = n / f->priv->chunk + pre - 1;
    }
    f->priv->lat = n * pct / 100 - n;
    if ((f->priv->lat = f->priv->lat / f->priv->chunk * f->priv->chunk) <= -n)
        f->priv->lat += f->priv->chunk;
    f->priv->lat += pre * f->priv->chunk;
    f->priv->lat_t = (long long)f->priv->lat * 8000 / f->priv->rate;
    n += pre * f->priv->chunk;
    f->priv->len = n;
    f->priv->len_t = (long long)n * 8000 / f->priv->rate;
    err = FUN_08095d80(f->priv->hw, &f->priv->dev);
    if (err) {
        pthread_mutex_unlock(&f->priv->mutex);
        return err;
    }
    f->priv->dev->pos->zero = 0;
    f->priv->dev->pos->start = f->priv->off + (int)media - f->priv->len;
    if (f->priv->dev->pos->start <= f->priv->off) {
        f->priv->dev->pos->start = f->priv->off;
        f->priv->dev->pos->len = -1;
        f->priv->dev->pos->clk = 0;
    } else {
        f->priv->dev->pos->len = f->priv->len;
        f->priv->dev->pos->clk = clk - f->priv->len_t;
    }
    f->priv->dev->state = 1;
    pthread_mutex_unlock(&f->priv->mutex);
    err = FUN_08095e80(f->priv->hw, 1);
    if (err)
        return err;
    f->priv->flags = 0x400;
    return 0;
}
