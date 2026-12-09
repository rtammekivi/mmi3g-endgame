/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct gw_buf;
struct gw_buf_vt {
    void *s0[7];
    int (*size)(gw_buf *a);
    unsigned char *(*data)(gw_buf *a);
    void *s9[2];
    int (*set_size)(gw_buf *a, unsigned n);
};
struct gw_buf {
    gw_buf_vt *vt;
};

struct gw_dev;
struct gw_dev_vt {
    void *s0[4];
    int (*config)(gw_dev *b, int a, int c, int d);
    int (*reset)(gw_dev *b);
    void *s6[2];
    int (*open)(gw_dev *b, int id, int arg, int mode);
    void *s9[16];
    int (*read)(gw_dev *b, unsigned char *p, unsigned *n, int f);
    void *s26;
    int (*write)(gw_dev *b, unsigned char *p, int *n, int f);
    void *s28[4];
    int (*wait_read)(gw_dev *b, int ms);
    int (*wait_write)(gw_dev *b, int ms);
};
struct gw_dev {
    gw_dev_vt *vt;
};

struct gw_cache;
struct gw_cache_vt {
    int (*get)(gw_cache *c, int arg, gw_dev **out);
    void *s1;
    int (*release)(gw_cache *c, gw_dev *b);
    void *s3;
    int (*busy)(gw_cache *c, gw_dev *b, int *out);
    int (*attach)(gw_cache *c, gw_dev *b, int f);
    int (*fail)(gw_cache *c, int arg, int f);
};
struct gw_cache {
    gw_cache_vt *vt;
};

struct gw_writer;

struct gw_link {
    void *vt;
    int x4;
    gw_buf *buf;
    gw_dev *dev;
    char w[8];
    int opened;
    int arg;
    int failed;
    int x36;
    gw_cache *cache;
};

void gw_put_u32(void *w, unsigned v, unsigned char *out) __asm__("FUN_0817e320");

static inline bool gw_failed(int r)
{
    return r < 0;
}

static inline bool gw_ok(int r)
{
    return r >= 0;
}

int gw_link_close(gw_link *l) __asm__("FUN_08232be0");
int gw_link_recv(gw_link *l) __asm__("FUN_08232ae0");

static inline int gw_link_attach(gw_link *l, gw_dev *b, int arg)
{
    b->vt->reset(b);
    b->vt->config(b, 1, 2, 0);
    l->cache->vt->attach(l->cache, l->dev, 0);
    return l->dev->vt->open(l->dev, 0x9c42, arg, 2);
}

static inline int gw_link_send(gw_link *l)
{
    int n = l->buf->vt->size(l->buf);
    if (gw_failed(l->dev->vt->wait_write(l->dev, 3000))) {
        gw_link_close(l);
        return 0x8000000a;
    }
    gw_put_u32(l->w, n - 4, l->buf->vt->data(l->buf));
    return l->dev->vt->write(l->dev, l->buf->vt->data(l->buf), &n, 0);
}

int gw_link_call(gw_link *l, int arg) __asm__("FUN_08232c20");
int gw_link_call(gw_link *l, int arg)
{
    int err = 0;
    if (l->dev) {
        if (gw_failed(gw_link_send(l))) {
            err = gw_link_attach(l, l->dev, arg);
            if (gw_ok(err))
                err = gw_link_send(l);
        }
        if (gw_ok(err))
            err = gw_link_recv(l);
    }
    if (gw_failed(err)) {
        gw_link_close(l);
        l->cache->vt->fail(l->cache, l->arg, 1);
        return 0x8000004f;
    }
    return err;
}
