/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_ops {
    int (*init)(void *ctx);
    void (*close)(void *ctx);
    int (*open)(void *ctx, const char *name, void *ev, void *h);
    void *f0c;
    void *f10;
    void *f14;
};

struct dproto_drv {
    const char *name;
    int type;
    void (*getOps)(struct dproto_ops *ops);
};

struct dproto {
    struct dproto *self;
    int type;
    int f8;
    int f12;
    char pad010[0x28 - 0x10];
    char ctx[0x1690 - 0x28];
    struct dproto_ops ops;
};

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void dproto_Event(void) __asm__("FUN_080ae9e4");

extern const struct dproto_drv dproto_drivers[] __asm__("d_0839f498+4");

int dproto_Open(struct dproto *h, const char *name, int type, int f8, int f12) __asm__("FUN_080ae574");

static int sDproto_GetOps(struct dproto_ops *ops, int type)
{
    int i;
    struct dproto_ops tmp;

    if (ops == 0)
        return 3;
    for (i = 0; dproto_drivers[i].name[0] != 0; i++) {
        if (dproto_drivers[i].type == type && dproto_drivers[i].getOps != 0) {
            dproto_drivers[i].getOps(&tmp);
            ops->init = tmp.init;
            ops->close = tmp.close;
            ops->open = tmp.open;
            ops->f0c = tmp.f0c;
            ops->f10 = tmp.f10;
            ops->f14 = tmp.f14;
            return 0;
        }
    }
    ops->init = 0;
    ops->close = 0;
    ops->open = 0;
    ops->f0c = 0;
    ops->f10 = 0;
    ops->f14 = 0;
    return 2;
}

int dproto_Open(struct dproto *h, const char *name, int type, int f8, int f12)
{
    if (h == 0)
        return 3;
    if (name == 0)
        return 3;
    if (f8 == 0)
        return 3;
    if (h != h->self)
        return 2;
    if (StarRec_PAL_strlen(name) != 17)
        return 2;
    h->f8 = f8;
    h->type = type;
    h->f12 = f12;
    if (sDproto_GetOps(&h->ops, type) != 0)
        return 2;
    if (h->ops.init != 0 && h->ops.init(h->ctx) != 0)
        return 2;
    if (h->ops.open == 0)
        return 0;
    if (h->ops.open(h->ctx, name, dproto_Event, h) == 0)
        return 0;
    if (h->ops.close != 0)
        h->ops.close(h->ctx);
    return 2;
}
