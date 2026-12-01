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
unsigned gw_get_u32(void *w, const unsigned char *in) __asm__("FUN_0817e4e0");

static inline bool gw_failed(int r)
{
    return r < 0;
}

static inline bool gw_ok(int r)
{
    return r >= 0;
}

int gw_link_attach(gw_link *l, gw_dev *b, int arg) __asm__("FUN_082329e0");
int gw_link_attach(gw_link *l, gw_dev *b, int arg)
{
    b->vt->reset(b);
    b->vt->config(b, 1, 2, 0);
    l->cache->vt->attach(l->cache, l->dev, 0);
    return l->dev->vt->open(l->dev, 0x9c42, arg, 2);
}

int gw_link_close(gw_link *l) __asm__("FUN_08232be0");

int gw_link_send(gw_link *l) __asm__("FUN_08232a40");
int gw_link_send(gw_link *l)
{
    int n = l->buf->vt->size(l->buf);
    if (l->dev->vt->wait_write(l->dev, 3000) < 0) {
        gw_link_close(l);
        return 0x8000000a;
    }
    gw_put_u32(l->w, n - 4, l->buf->vt->data(l->buf));
    return l->dev->vt->write(l->dev, l->buf->vt->data(l->buf), &n, 0);
}

int gw_link_recv(gw_link *l) __asm__("FUN_08232ae0");
int gw_link_recv(gw_link *l)
{
    unsigned char hdr[4];
    unsigned n = 4;
    unsigned len;
    int r;

    if (__builtin_expect(gw_failed(l->dev->vt->wait_read(l->dev, 3000)), 0)) {
        gw_link_close(l);
        return 0x8000000a;
    }
    r = l->dev->vt->read(l->dev, hdr, &n, 0);
    if (gw_ok(r)) {
        len = gw_get_u32(l->w, hdr);
        r = 0x8000000a;
        if (len <= 0xffff) {
            r = l->dev->vt->read(l->dev, l->buf->vt->data(l->buf), &len, 0);
            l->buf->vt->set_size(l->buf, len);
        }
    }
    if (gw_failed(r))
        gw_link_close(l);
    return r;
}
