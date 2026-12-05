/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __movstr_i4_odd=0x0804527c */
struct fy_sps {
    int w[0x5a4 / 4];
};

struct fy_pps {
    int w[0x1dc / 4];
};

struct fy_slice {
    int w[0xc1c / 4];
};

struct fy_event {
    int type;
    int x4;
    fy_pps pps;
    fy_slice slice;
    fy_sps sps;
    int x13a4[4];
    int a;
    int b;
    long bufs[3];
};

struct fy_queue;

int fy_post(fy_queue *q, fy_event *ev, int timeout) __asm__("FUN_081d4ae0");

struct fy_sink {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void signal();
};

struct fy_store {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual int put(int idx, void *p);
};

struct fy_frame {
    fy_store *store;
    void *buf0;
    int x8;
    void *buf1;
    int x16;
    void *buf2;
};

struct fy_ctx {
    char pad0[64];
    fy_frame frame;
};

struct fy_parser {
    int x0;
    int x4;
    char pad0[60];
    fy_ctx ctx;
};

static inline fy_queue *fy_q(fy_parser *p)
{
    return (fy_queue *)((char *)p + 0x7dd8);
}

static inline fy_sink *fy_snk(fy_parser *p)
{
    return (fy_sink *)((char *)p + 4);
}

int fy_ev_picture(fy_parser *p, const fy_pps *pps, const fy_slice *slice) __asm__("FUN_081d3fe0");

int fy_ev_picture(fy_parser *p, const fy_pps *pps, const fy_slice *slice)
{
    fy_event ev;
    fy_ctx *c = &p->ctx;

    c->frame.store->put(0, c->frame.buf0);
    c->frame.store->put(1, c->frame.buf1);
    c->frame.store->put(2, c->frame.buf2);
    ev.type = 1;
    ev.pps = *pps;
    ev.slice = *slice;
    ev.bufs[0] = (long)c->frame.buf0;
    ev.bufs[1] = (long)c->frame.buf1;
    ev.bufs[2] = (long)c->frame.buf2;
    fy_post(fy_q(p), &ev, -1);
    fy_snk(p)->signal();
    return 0;
}
