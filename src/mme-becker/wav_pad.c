#include <stdlib.h>
#include <stdint.h>

extern int wav_alaw_base[] __asm__("d_08224cf0");

struct wp_info {
    char b[0x3f8];
    int f3f8;
    char b2[0x460 - 0x3fc];
};

struct wp_priv {
    char pad[0x38];
    void *readlist;
    void *list3c;
    char pad2[0x7c - 0x40];
    void *f7c;
    void *f80;
    void *f84;
    char pad3[0x90 - 0x88];
    void *pool;
};

struct wp_obj;

struct wp_pad {
    int type;
    char *name;
    int f8;
    unsigned flags;
    struct wp_info info;
    struct wp_obj *filter;
};

struct wp_obj {
    int type;
    char *name;
    struct wp_pad *pad2;
    struct wp_pad *pad;
    struct wp_priv *priv;
};

int wav_parser_start(void *a, void *b, void *c, int *done) __asm__("FUN_08079580");
int MmfAllocateReadlist(void **list, struct wp_pad *pad, int a, int b);
int MmfAcquireReadList(void *list, void **out);
int MmfFreeReadlist(void *list);
int MmfFreeMraPool(void *pool);

int wav_parser_run(void *a, void *b, void *c, int *done)
{
    if (*done == 0 && c != NULL) {
        *done = 1;
        if (wav_parser_start(a, b, c, done) == 0)
            goto fail;
    }
    return 0;
fail:
    return 90;
}

int wav_pad_set_info(struct wp_pad *p, struct wp_info *info)
{
    if (p == NULL || info == NULL)
        return 22;
    if (!(p->flags & 1))
        return 0xfa9;
    if (p->flags & 2)
        return 0xfab;
    p->info = *info;
    return 0;
}

int wav_pad_set_7c(struct wp_pad *p, void *x)
{
    if (p == NULL || x == NULL)
        return 22;
    p->filter->priv->f7c = x;
    p->flags |= 2;
    return 0;
}

int wav_pad_set_80(struct wp_pad *p, void *a, void *b)
{
    if (p == NULL || p->filter == NULL || a == NULL || b == NULL)
        return 22;
    if (!(p->flags & 1))
        return 0xfa9;
    if (!(p->flags & 2))
        return 0xfac;
    p->filter->priv->f80 = a;
    p->filter->priv->f84 = b;
    return 0;
}

int wav_pad_open(struct wp_pad *p)
{
    int r;

    if (p->flags & 1)
        return 0xfad;
    if ((r = MmfAllocateReadlist(&p->filter->priv->readlist, p->filter->pad2, 2, 2)) != 0)
        return r;
    if ((r = MmfAcquireReadList(p->filter->priv->readlist, &p->filter->priv->list3c)) != 0)
        return r;
    p->flags |= 1;
    return 0;
}

int wav_pad_close(struct wp_pad *p)
{
    if (!(p->flags & 1))
        return 0xfaf;
    p->flags &= ~1;
    MmfFreeReadlist(p->filter->priv->readlist);
    p->filter->priv->readlist = NULL;
    if (p->filter->priv->pool != NULL)
        MmfFreeMraPool(p->filter->priv->pool);
    p->filter->priv->pool = NULL;
    return 0;
}

int wav_pad_get_info(struct wp_pad *p, struct wp_info *info, int *done)
{
    if (*done != 0)
        return 0;
    *done = 1;
    *info = p->info;
    return 100;
}

int wav_pad_same_format(void *o, struct wp_pad *a, struct wp_pad *b)
{
    if (b->info.f3f8 != a->info.f3f8)
        return 0;
    return 100;
}

int wav_pad_set_info2(struct wp_pad *p, struct wp_info *info)
{
    if (p == NULL || info == NULL)
        return 22;
    if (!(p->flags & 1))
        return 0xfae;
    if (p->flags & 8)
        return 0xfb0;
    p->info = *info;
    p->flags |= 8;
    return 0;
}

short wav_alaw_to_linear(unsigned char a)
{
    unsigned sign;
    unsigned m;
    int t;
    int r;

    a ^= 0x55;
    sign = a & 0x80;
    m = a & 0x7f;
    t = m;
    if (m > 15) {
        t >>= 4;
        m &= 15;
        r = wav_alaw_base[t] + (m << (t + 3));
    } else
        r = t * 16 + 8;
    if (!sign)
        r = -r;
    return (short)r;
}
