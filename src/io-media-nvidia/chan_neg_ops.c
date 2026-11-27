/* asmtree-cflags: -gcc=2.95 -O2 */
struct cn_neg {
    char pad0[0x3f8];
    int fmt;
    char pad1[0x460 - 0x3fc];
};

struct cn_priv {
    int pad0[8];
    void *h;
    int f36;
    int pad1[24];
    int f136;
    int f140;
    int f144;
    void *f148;
};

struct cn_filter {
    int pad0[2];
    int f8;
    int pad1;
    struct cn_priv *priv;
};

struct cn_chan {
    int pad0[2];
    int type;
    unsigned flags;
    struct cn_neg neg;
    struct cn_filter *filter;
};

int FUN_08093660(void *a, void *b, void *c, int *d) __asm__("FUN_08093660");
int FUN_08095b40(void **h, int x, int a, int b) __asm__("FUN_08095b40");
int FUN_08095d80(void *h, int *p) __asm__("FUN_08095d80");
void FUN_08095d20(void *h) __asm__("FUN_08095d20");
void FUN_08096040(void *p) __asm__("FUN_08096040");

int FUN_08094120(void *a, void *b, void *c, int *d)
{
    if (*d == 0) {
        *d = 1;
        if (!FUN_08093660(a, b, c, d))
            goto out;
    }
    return 0;
out:
    return 80;
}

int FUN_08094160(struct cn_chan *ch, struct cn_neg *src)
{
    if (!ch || !src)
        return 22;
    if (!(ch->flags & 1))
        return 0xfa9;
    if (ch->flags & 2)
        return 0xfab;
    ch->neg = *src;
    return 0;
}

int FUN_080941c0(struct cn_chan *ch, int x)
{
    if (!ch || !x)
        return 22;
    ch->filter->priv->f136 = x;
    ch->flags |= 2;
    return 0;
}

int FUN_08094200(struct cn_chan *ch, int a, int b)
{
    if (!ch || !ch->filter || !a || !b)
        return 22;
    if (!(ch->flags & 1))
        return 0xfa9;
    if (!(ch->flags & 2))
        return 0xfac;
    ch->filter->priv->f140 = a;
    ch->filter->priv->f144 = b;
    return 0;
}

int FUN_08094260(struct cn_chan *ch)
{
    int r;

    if (ch->flags & 1)
        return 0xfad;
    r = FUN_08095b40(&ch->filter->priv->h, ch->filter->f8, 2, 2);
    if (r)
        return r;
    r = FUN_08095d80(ch->filter->priv->h, &ch->filter->priv->f36);
    if (r)
        return r;
    ch->flags |= 1;
    return 0;
}

int FUN_080942e0(struct cn_chan *ch)
{
    if (!ch)
        return 22;
    if (!(ch->flags & 1))
        return 0xfaf;
    ch->flags &= ~1;
    FUN_08095d20(ch->filter->priv->h);
    ch->filter->priv->h = 0;
    if (ch->filter->priv->f148)
        FUN_08096040(ch->filter->priv->f148);
    ch->filter->priv->f148 = 0;
    return 0;
}

int FUN_08094360(struct cn_chan *ch, struct cn_neg *dst, int *d)
{
    if (*d)
        return 0;
    *d = 1;
    *dst = ch->neg;
    return 100;
}

int FUN_080943a0(void *x, struct cn_chan *a, struct cn_chan *b)
{
    if (b->neg.fmt != a->neg.fmt)
        return 0;
    return 100;
}

int FUN_080943e0(struct cn_chan *ch, struct cn_neg *src)
{
    if (!ch || !src)
        return 22;
    if (!(ch->flags & 1))
        return 0xfae;
    if (ch->flags & 8)
        return 0xfb0;
    ch->neg = *src;
    ch->flags |= 8;
    return 0;
}
