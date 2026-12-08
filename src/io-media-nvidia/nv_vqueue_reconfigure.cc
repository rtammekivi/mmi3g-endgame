/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: _ZNSs6assignEPKcj=0x08044fe8 _ZNSs4_Rep11_S_terminalE=0x08380540 strlen=0x08045d20 _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" unsigned strlen(const char *s);
extern "C" int atexit(void (*f)(void));

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" void *_Znaj(unsigned int n);
void nv_vq_trace_tcf(void) __asm__("FUN_080e8060");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nv_vq_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_size_differs[] __asm__("s_082ae40c");
extern const char s_size_playing[] __asm__("s_082ae434");
extern const char s_size_rejected[] __asm__("s_082ae458");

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
    const char *c_str() const
    {
        unsigned n = size();
        data()[n] = Rep::terminal;
        return data();
    }
};

struct NvVqBuf {
    int x0;
    int x4;
    int x8;
    unsigned char *data;
    unsigned len;
};

struct NvVqSink {
    virtual int v0();
    virtual int v1();
    virtual int put(NvVqBuf *b);
    virtual int put_direct(NvVqBuf *b);
    virtual int flush();
    virtual int pause();
    virtual int stop();
};

struct NvVqListener {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int notify(int what, int arg);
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

struct NvVqEvent {
    char pad[4];
};

struct NvVqInfo {
    int x0;
    NvVqTimer timer;
    NvStr name;
    int type;
    int pts;
    int state;
    int fourcc;
    int width;
    int height;
    float aspect;
    float rate;
};

struct NvVqSeq {
    int x0;
    int x4;
    int width;
    int height;
    int x16;
    char profile;
    char pad21[3];
    int f24;
    int f28;
    int f32;
    int f36;
    char level;
};

struct NvVqMsg {
    int x0;
    int x4;
    int x8;
    int flags;
    NvVqSeq *seq;
};

struct NvVqState {
    int started;
    char profile;
    char pad5[3];
    int f8;
    int f12;
    int f16;
    int f20;
    char level;
    char pad25[3];
    int clock;
    int waiting;
    NvVqListener *listener;
    NvVqEvent ev;
};

struct NvVq {
    char pad[0x7c];
    NvVqHost host;
    NvVqStream stream;
    NvVqInfo info;
    NvVqState st;
};

static inline bool NV_FAILED(int r) { return r < 0; }

int nv_vq_stream_start(NvVqStream *s) __asm__("FUN_081a0980");
int nv_vq_stream_config(NvVqStream *s, const char *name, int pts) __asm__("FUN_081a09e0");
int nv_vq_stream_rename(NvVqStream *s, const char *name) __asm__("FUN_081a0a80");
int nv_vq_stream_flush(NvVqStream *s) __asm__("FUN_081a0b40");
int nv_vq_probe(NvVq *q, const char *name, int type) __asm__("FUN_080e70a0");
int nv_vq_ev_signal(NvVqEvent *e) __asm__("FUN_08165a80");
extern "C" long long __divdi3(long long a, long long b) __asm__("__divdi3_i4");

int nv_vq_reconfigure(NvVq *q, const char *name, int type) __asm__("FUN_080e6980");
int nv_vq_reconfigure(NvVq *q, const char *name, int type)
{
    if (__builtin_expect(type != 12, 0))
        return 0x8000000f;
    NvVqInfo *i = &q->info;
    int w = i->width;
    int h = i->height;
    float *pa = &q->info.aspect;
    float *pr = &q->info.rate;
    float rate = *pr;
    float aspect = *pa;
    int r = nv_vq_probe(q, name, 12);
    if (NV_FAILED(r))
        return r;
    if (__builtin_expect(i->width == w, 1) && __builtin_expect(i->height == h, 0)) {
        q->info.name.assign(name);
        i->type = type;
        nv_vq_stream_rename(&q->stream, name);
        return 0;
    }
    nv_trace_print(nv_trace_get(), 1, s_size_differs);
    nv_trace_print(nv_trace_get(), 1, s_size_playing, q->info.name.c_str(), w, h);
    nv_trace_print(nv_trace_get(), 1, s_size_rejected, name, i->height, i->height);
    __asm__ volatile ("");
    __asm__ volatile ("");
    __asm__ volatile ("");
    __asm__ volatile ("");
    __asm__ volatile ("");
    __asm__ volatile ("");
    __asm__ volatile ("");
    __asm__ volatile ("");
    i->width = w;
    i->height = h;
    __asm__ ("" : "+f" (rate));
    *pa = aspect;
    *pr = rate;
    return 0x8000000f;
}
