/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct gw_dev;

struct gw_cache;
struct gw_cache_vt {
    int (*get)(gw_cache *c, int arg, gw_dev **out);
    void *s1;
    int (*release)(gw_cache *c, gw_dev *b);
    void *s3;
    int (*busy)(gw_cache *c, gw_dev *b, int *out);
};
struct gw_cache {
    gw_cache_vt *vt;
};

struct gw_link {
    void *vt;
    int x4;
    void *buf;
    gw_dev *dev;
    char w[8];
    int connected;
    int arg;
    int failed;
    int x36;
    gw_cache *cache;
};

int gw_link_connect(gw_link *l, int arg) __asm__("FUN_08232e20");

static inline int gw_ok(int r)
{
    return r >= 0;
}

static inline int gw_failed(int r)
{
    return r < 0;
}

int gw_link_open(gw_link *l, int arg) __asm__("FUN_08232fa0");
int gw_link_open(gw_link *l, int arg)
{
    int err = 0;
    l->arg = arg;
    if (l->dev) {
        int busy = 0;
        l->cache->vt->busy(l->cache, l->dev, &busy);
        if (busy) {
            l->cache->vt->release(l->cache, l->dev);
            l->dev = 0;
        }
    }
    if (!l->dev) {
        err = l->cache->vt->get(l->cache, arg, &l->dev);
        if (gw_ok(err) && !l->connected) {
            l->connected = 1;
            err = gw_link_connect(l, arg);
            if (!l->dev) {
                err = l->cache->vt->get(l->cache, arg, &l->dev);
                if (gw_failed(err))
                    return err;
                err = gw_link_connect(l, arg);
            }
            if (gw_failed(err))
                l->failed = 1;
        }
    }
    return err;
}
