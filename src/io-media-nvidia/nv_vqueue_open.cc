/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZNSs6assignEPKcj=0x08044fe8 _ZNSs4_Rep11_S_terminalE=0x08380540 strlen=0x08045d20 */
extern "C" unsigned strlen(const char *s);

struct NvStr {
    struct Rep {
        static const char terminal __asm__("_ZNSs4_Rep11_S_terminalE");
        unsigned len;
        unsigned cap;
        int ref;
    };
    char *p;
    char *data() const { return p; }
    Rep *rep() const { return &((reinterpret_cast<Rep *>(data()))[-1]); }
    unsigned size() const { return rep()->len; }
    NvStr &assign(const char *s, unsigned n) __asm__("_ZNSs6assignEPKcj");
    NvStr &assign(const char *s) { return assign(s, strlen(s)); }
};

struct NvVqSink {
    virtual int v0();
};

struct NvVqHost {
    int x0;
    int x4;
    int x8;
    NvVqSink *sink;
};

struct NvVqTimer {
    char pad[24];
};

struct NvVqStream {
    char pad[0x1f0];
};

struct NvVqInfo {
    int x0;
    NvVqTimer timer;
    NvStr name;
    int type;
    int x36;
    int state;
    int fourcc;
    int width;
    int height;
    float aspect;
    float rate;
};

struct NvVq {
    char pad[0x7c];
    NvVqHost host;
    NvVqStream stream;
    NvVqInfo info;
};

static inline bool NV_FAILED(int r) { return r < 0; }

int nv_vq_timer_init(NvVqTimer *t, int x) __asm__("FUN_0819b8e0");
int nv_vq_timer_fini(NvVqTimer *t) __asm__("FUN_0819bba0");
int nv_vq_stream_open(NvVqStream *s, NvVqTimer *t) __asm__("FUN_081a0900");
int nv_vq_stream_close(NvVqStream *s) __asm__("FUN_081a0940");
int nv_vq_probe(NvVq *q, const char *name, int type) __asm__("FUN_080e70a0");

int nv_vq_open(NvVq *q, NvVqSink *sink) __asm__("FUN_080e6580");
int nv_vq_open(NvVq *q, NvVqSink *sink)
{
    q->host.sink = sink;
    int r = nv_vq_timer_init(&q->info.timer, 0);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_vq_stream_open(&q->stream, &q->info.timer);
    if (NV_FAILED(r))
        return r;
    return 0;
}

int nv_vq_close(NvVq *q) __asm__("FUN_080e6600");
int nv_vq_close(NvVq *q)
{
    nv_vq_stream_close(&q->stream);
    nv_vq_timer_fini(&q->info.timer);
    return 0;
}

int nv_vq_set_type(NvVq *q, const char *name, int type) __asm__("FUN_080e6640");
int nv_vq_set_type(NvVq *q, const char *name, int type)
{
    q->info.state = 0;
    switch (type) {
    case 1:
    case 2:
    case 3:
    case 28:
    case 29:
    case 30:
        q->info.state = 2;
        break;
    case 12:
    case 38: {
        int r = nv_vq_probe(q, name, type);
        if (r < 0)
            return r;
        q->info.fourcc = type == 12 ? 0x4745504d : 0x34363248;
        q->info.state = 1;
        break;
    }
    default:
        return 0x80000018;
    }
    q->info.name.assign(name);
    q->info.type = type;
    return 0;
}
