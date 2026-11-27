#include <stdlib.h>
#include <stdint.h>

struct mp_info {
    char b[0x3f8];
    int f3f8;
    char b2[0x460 - 0x3fc];
};

struct mp_priv {
    char pad[0x20];
    void *readlist;
    void *list24;
    char pad2[0x88 - 0x28];
    void *f88;
    void *f8c;
    void *f90;
    void *pool;
};

struct mp_obj;

struct mp_pad {
    int type;
    char *name;
    int f8;
    unsigned flags;
    struct mp_info info;
    struct mp_obj *filter;
};

struct mp_obj {
    int type;
    char *name;
    struct mp_pad *pad2;
    struct mp_pad *pad;
    struct mp_priv *priv;
};

int mpega_parser_start(void *a, void *b, void *c, int *done) __asm__("FUN_0810e2e0");
int MmfAllocateReadlist(void **list, struct mp_pad *pad, int a, int b);
int MmfAcquireReadList(void *list, void **out);
int MmfFreeReadlist(void *list);
int MmfFreeMraPool(void *pool);

int mpega_parser_run(void *a, void *b, void *c, int *done)
{
    if (*done == 0) {
        *done = 1;
        if (mpega_parser_start(a, b, c, done) == 0)
            goto fail;
    }
    return 0;
fail:
    return 80;
}

int mpega_pad_set_info(struct mp_pad *p, struct mp_info *info)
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

int mpega_pad_set_88(struct mp_pad *p, void *x)
{
    if (p == NULL || x == NULL)
        return 22;
    p->filter->priv->f88 = x;
    p->flags |= 2;
    return 0;
}

int mpega_pad_set_8c(struct mp_pad *p, void *a, void *b)
{
    if (p == NULL || p->filter == NULL || a == NULL || b == NULL)
        return 22;
    if (!(p->flags & 1))
        return 0xfa9;
    if (!(p->flags & 2))
        return 0xfac;
    p->filter->priv->f8c = a;
    p->filter->priv->f90 = b;
    return 0;
}

int mpega_pad_open(struct mp_pad *p)
{
    int r;

    if (p->flags & 1)
        return 0xfad;
    if ((r = MmfAllocateReadlist(&p->filter->priv->readlist, p->filter->pad2, 2, 2)) != 0)
        return r;
    if ((r = MmfAcquireReadList(p->filter->priv->readlist, &p->filter->priv->list24)) != 0)
        return r;
    p->flags |= 1;
    return 0;
}

int mpega_pad_close(struct mp_pad *p)
{
    if (p == NULL)
        return 22;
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

int mpega_pad_get_info(struct mp_pad *p, struct mp_info *info, int *done)
{
    if (*done != 0)
        return 0;
    *done = 1;
    *info = p->info;
    return 100;
}

int mpega_pad_same_format(void *o, struct mp_pad *a, struct mp_pad *b)
{
    if (b->info.f3f8 != a->info.f3f8)
        return 0;
    return 100;
}

int mpega_pad_set_info2(struct mp_pad *p, struct mp_info *info)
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
