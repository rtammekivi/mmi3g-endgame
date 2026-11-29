/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: puts=0x080452ac */
extern "C" int puts(const char *s);
extern "C" void *memset(void *d, int c, unsigned int n);
extern const char s_pb_fail[] __asm__("s_082b4c00");
extern const char s_ev_fail[] __asm__("s_082b4bc8");

struct nvdsp_ids {
    int client;
    int dev;
};

struct nvdsp_quad {
    int a;
    int b;
    int c;
    int d;
};

struct nvdsp_triple {
    int a;
    int b;
    int c;
};

struct nvdsp_chan {
    int x00;
    long put;
    long get;
    nvdsp_ids ids;
    long long x14;
    int flags;
    int ev1;
    int ev0;
    int size;
    int x2c;
    int x30;
    long pb;
    long base;
    long x3c;
    long x40;
};

struct nvdsp_chan_cfg {
    int x00;
    int x04;
    int a;
    int c;
    int b;
    int d;
};

struct nvdsp_chan_req {
    int client;
    int dev;
    int arg;
    long type;
    int ev0;
    int ev1;
    int flags;
    int a;
    int b;
    int c;
    int d;
    int x2c;
    long long x30;
};

int nvdsp_call(int cmd, void *p, int n) __asm__("FUN_081570c0");
int nvdsp_call_free(int cmd, void *p) __asm__("FUN_08157640");
int nvdsp_mem_alloc(nvdsp_chan *x, int flags, int size, long *out, long *out2) __asm__("FUN_081592a0");

int nvdsp_chan_open(nvdsp_chan *c, int arg, nvdsp_chan_cfg *g) __asm__("FUN_08159060");
int nvdsp_chan_open(nvdsp_chan *c, int arg, nvdsp_chan_cfg *g)
{
    nvdsp_chan_req s;
    nvdsp_triple t;
    nvdsp_quad q;
    nvdsp_quad e;
    int err = nvdsp_mem_alloc(c, c->flags, c->size, &c->pb, &c->base);
    if (err) {
        puts(s_pb_fail);
        goto fail;
    }
    memset(&q, 0, sizeof q);
    c->put = c->base;
    c->get = c->base;
    c->x3c = c->base;
    c->x40 = c->base;
    q.a = c->ids.client;
    q.b = c->ids.dev;
    q.c = 0;
    if (nvdsp_call(6, &q, 16))
        puts(s_ev_fail);
    c->ev0 = q.c;
    memset(&q, 0, sizeof q);
    q.a = c->ids.client;
    q.b = c->ids.dev;
    q.c = 0;
    if (nvdsp_call(6, &q, 16))
        puts(s_ev_fail);
    c->ev1 = q.c;
    memset(&s, 0, sizeof s);
    s.client = c->ids.client;
    s.dev = c->ids.dev;
    s.arg = arg;
    s.ev0 = c->ev0;
    s.ev1 = c->ev1;
    s.flags = c->flags;
    s.type = 2;
    s.a = g->a;
    s.c = g->c;
    s.b = g->b;
    s.d = g->d;
    if (nvdsp_call(4, &s, 56) == 0) {
        c->x14 = s.x30;
        return 0;
    }
fail:
    if (c->ids.client && c->ids.dev) {
        memset(&t, 0, sizeof t);
        t.a = c->ids.client;
        t.b = c->ids.dev;
        t.c = arg;
        nvdsp_call_free(4, &t);
        memset(&t, 0, sizeof t);
        t.a = c->ids.client;
        t.b = c->ids.dev;
        t.c = arg;
        nvdsp_call_free(4, &t);
        memset(&e, 0, sizeof e);
        e.a = c->ids.client;
        e.b = c->ids.dev;
        e.c = c->ev1;
        nvdsp_call_free(13, &e);
        memset(&e, 0, sizeof e);
        e.a = c->ids.client;
        e.b = c->ids.dev;
        e.c = c->ev0;
        nvdsp_call_free(13, &e);
    }
    return -1;
}
