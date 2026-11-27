/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct gw_dev;

struct gw_cache;
struct gw_cache_vt {
    void *s0[2];
    int (*release)(gw_cache *c, gw_dev *b);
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

int gw_link_close(gw_link *l) __asm__("FUN_08232be0");
int gw_link_close(gw_link *l)
{
    int err = 0x8000000a;
    gw_dev *d = l->dev;
    if (d) {
        l->cache->vt->release(l->cache, d);
        l->dev = 0;
        err = 0;
    }
    return err;
}
