#include <stdlib.h>
#include <stdint.h>

struct wmp_info {
    int w[0x118];
};

struct wmp_priv {
    char pad[0x10];
    void *readlist;
    void *list14;
    char pad2[0x80 - 0x18];
    void *f80;
    void *f84;
    void *f88;
    void *pool;
    char pad3[0x11c - 0x90];
    int f11c;
    char drm[4];
};

struct wmp_obj;

struct wmp_pad {
    int type;
    char *name;
    int f8;
    unsigned flags;
    struct wmp_info info;
    struct wmp_obj *filter;
};

struct wmp_obj {
    int type;
    char *name;
    struct wmp_pad *pad;
    struct wmp_pad *pad2;
    struct wmp_priv *priv;
};

int AoLog(int level, const char *fmt, ...);
int wma9_parser_start(void *a, void *b, void *c, int *done);
int MmfAllocateReadlist(void **list, struct wmp_pad *pad, int a, int b);
int MmfAcquireReadList(void *list, void **out);
int MmfFreeReadlist(void *list);
int MmfFreeMraPool(void *pool);

int wma9_parser_run(void *a, void *b, void *c, int *done)
{
    if (*done == 0) {
        *done = 1;
        if (wma9_parser_start(a, b, c, done) == 0)
            goto fail;
    }
    return 0;
fail:
    return 80;
}

int wma9_pad_set_info(struct wmp_pad *p, struct wmp_info *info)
{
    struct wmp_priv *v = p->filter->priv;
    char *s;

    if (v->f11c != 0 && (s = v->drm)[0] == 'D' && s[1] == 'R' && s[2] == 'M' && s[3] == 0) {
        AoLog(5, "WMA_PARSER DRM encryped file detected");
        return 0xfd0;
    }
    p->info = *info;
    return 0;
}

int wma9_pad_set_80(struct wmp_pad *p, void *x)
{
    p->filter->priv->f80 = x;
    p->flags |= 2;
    return 0;
}

int wma9_pad_set_84(struct wmp_pad *p, void *a, void *b)
{
    if (p == NULL || p->filter == NULL || a == NULL || b == NULL)
        return 22;
    if (!(p->flags & 1))
        return 0xfa9;
    if (!(p->flags & 2))
        return 0xfac;
    p->filter->priv->f84 = a;
    p->filter->priv->f88 = b;
    return 0;
}

int wma9_pad_open(struct wmp_pad *p)
{
    int r;

    if (p->flags & 1)
        return 0xfad;
    if ((r = MmfAllocateReadlist(&p->filter->priv->readlist, p->filter->pad, 2, 2)) != 0)
        return r;
    if ((r = MmfAcquireReadList(p->filter->priv->readlist, &p->filter->priv->list14)) != 0)
        return r;
    p->flags |= 1;
    return 0;
}

int wma9_pad_close(struct wmp_pad *p)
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

int wma9_pad_get_info(struct wmp_pad *p, struct wmp_info *info, int *done)
{
    if (*done != 0)
        return 0;
    *done = 1;
    *info = p->info;
    return 100;
}

int wma9_pad_same_format(void)
{
    return 100;
}

int wma9_pad_set_info2(struct wmp_pad *p, struct wmp_info *info)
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
