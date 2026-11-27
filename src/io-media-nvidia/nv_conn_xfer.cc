/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
#define HB_V(n) virtual void v##n()
struct hb_msg {
    HB_V(0); HB_V(1); HB_V(2); HB_V(3); HB_V(4); HB_V(5); HB_V(6);
    virtual int size();
    virtual unsigned char *data();
    HB_V(9); HB_V(10);
    virtual int set_size(unsigned n);
};

struct hb_dev {
    HB_V(0); HB_V(1); HB_V(2); HB_V(3); HB_V(4); HB_V(5); HB_V(6); HB_V(7); HB_V(8); HB_V(9);
    HB_V(10); HB_V(11); HB_V(12); HB_V(13); HB_V(14); HB_V(15); HB_V(16); HB_V(17); HB_V(18); HB_V(19);
    HB_V(20); HB_V(21); HB_V(22); HB_V(23); HB_V(24);
    virtual int read(void *buf, void *len, int flags);
    HB_V(26);
    virtual int write(void *buf, void *len, int flags);
    HB_V(28); HB_V(29); HB_V(30); HB_V(31);
    virtual int wait_read(int ms);
    virtual int wait_write(int ms);
};

struct hb_cache {
    virtual int get(int arg, hb_dev **out);
    HB_V(1);
    virtual int release(hb_dev *d);
};

struct hb_conn {
    char x0[24];
    hb_msg *msg;
    hb_dev *dev;
    char x32[48];
    char w[4];
    int arg;
    char x88[12];
    hb_cache *cache;
};

void hb_put_u32(void *w, unsigned v, unsigned char *out) __asm__("FUN_0817e320");
unsigned hb_get_u32(void *w, const void *in) __asm__("FUN_0817e4e0");

int hb_conn_close(hb_conn *c) __asm__("FUN_082489a0");

static inline bool hb_failed(int r)
{
    return r < 0;
}

static inline bool hb_ok(int r)
{
    return r >= 0;
}

int hb_conn_send(hb_conn *c) __asm__("FUN_08248800");
int hb_conn_send(hb_conn *c)
{
    int n = c->msg->size();
    if (__builtin_expect(hb_failed(c->dev->wait_write(3000)), 0)) {
        hb_conn_close(c);
        return 0x8000000a;
    }
    hb_put_u32(c->w, n - 4, c->msg->data());
    return c->dev->write(c->msg->data(), &n, 0);
}

int hb_conn_recv(hb_conn *c) __asm__("FUN_082488a0");
int hb_conn_recv(hb_conn *c)
{
    unsigned char hdr[4];
    int n = 4;
    unsigned len;
    int r;

    if (__builtin_expect(hb_failed(c->dev->wait_read(3000)), 0)) {
        hb_conn_close(c);
        return 0x8000000a;
    }
    r = c->dev->read(hdr, &n, 0);
    if (hb_ok(r)) {
        len = hb_get_u32(c->w, hdr);
        r = 0x8000000a;
        if (len <= 0x3ff) {
            r = c->dev->read(c->msg->data(), &len, 0);
            c->msg->set_size(len);
        }
    }
    if (hb_failed(r))
        hb_conn_close(c);
    return r;
}

int hb_conn_close(hb_conn *c)
{
    int r = 0x8000000a;
    if (__builtin_expect(c->dev != 0, 1)) {
        c->cache->release(c->dev);
        c->dev = 0;
        r = 0;
    }
    return r;
}

int hb_conn_open(hb_conn *c, int arg) __asm__("FUN_082489e0");
int hb_conn_open(hb_conn *c, int arg)
{
    int r = 0;
    c->arg = arg;
    if (!c->dev)
        r = c->cache->get(arg, &c->dev);
    return r;
}
