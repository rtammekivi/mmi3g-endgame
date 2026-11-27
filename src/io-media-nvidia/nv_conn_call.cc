/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
#define HB_V(n) virtual void v##n()
struct hb_dev;

struct hb_cache {
    HB_V(0); HB_V(1); HB_V(2); HB_V(3); HB_V(4); HB_V(5);
    virtual int invalidate(int arg, int flag);
};

struct hb_conn {
    char x0[28];
    hb_dev *dev;
    char x32[52];
    int arg;
    char x88[12];
    hb_cache *cache;
};

int hb_conn_send(hb_conn *c) __asm__("FUN_08248800");
int hb_conn_recv(hb_conn *c) __asm__("FUN_082488a0");
int hb_conn_close(hb_conn *c) __asm__("FUN_082489a0");
int hb_conn_connect(hb_conn *c) __asm__("FUN_08248c60");

static inline bool hb_failed(int r)
{
    return r < 0;
}

static inline bool hb_ok(int r)
{
    return r >= 0;
}

int hb_conn_call(hb_conn *c) __asm__("FUN_08247600");
int hb_conn_call(hb_conn *c)
{
    int r = 0;
    if (c->dev) {
        if (hb_failed(hb_conn_send(c))) {
            hb_conn_close(c);
            r = hb_conn_connect(c);
            if (hb_ok(r))
                r = hb_conn_send(c);
        }
        if (hb_ok(r))
            r = hb_conn_recv(c);
    }
    if (__builtin_expect(hb_failed(r), 0)) {
        c->cache->invalidate(c->arg, 1);
        hb_conn_close(c);
        return 0x8000004f;
    }
    return r;
}
