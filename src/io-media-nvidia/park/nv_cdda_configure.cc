/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c fprintf=0x0804557c memcpy=0x0804524c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" {
void *memcpy(void *d, const void *s, unsigned int n);
int fprintf(void *f, const char *fmt, ...);
int atexit(void (*fn)(void));
}

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_cdda_trace_tcf(void) __asm__("FUN_0810d980");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_m_pt[] __asm__("s_082b0fc4");
extern const char s_assert[] __asm__("s_082b0ec4");
extern const char s_nvptr_h[] __asm__("s_082b0f14");
extern const char s_not_open[] __asm__("s_082b1068");
extern const char s_demux_cfg[] __asm__("s_082b1080");
extern const char s_demux_info[] __asm__("s_082b10a8");
extern const char s_bad_track[] __asm__("s_082b10d0");
extern const char s_no_conf[] __asm__("s_082b10ec");
extern const char s_no_cfg[] __asm__("s_082b1114");

#define NV_STDERR ((void *)0x08380678)

struct nv_place {
};
inline void *operator new(unsigned int, void *p, nv_place) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf(new char[0x2000]) {}
};

static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(nv_cdda_trace_tcf);
    }
    return &nv_trace_obj;
}

static inline bool NV_FAILED(int r) { return r < 0; }

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
};

struct cd_tracer {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual int Log(int ctx, int code);
};

struct cd_scope {
    cd_tracer *t;
    int code;
    int ctx;
    cd_scope(cd_tracer *tr, int c, int id) : code(11), ctx(c)
    {
        *(int *)&t = (int)tr;
        if (t && ctx != -1)
            { t->Log(ctx, id); }
    }
    ~cd_scope()
    {
        if (t && ctx != -1)
            { t->Log(ctx, code); }
    }
};

struct cd_conf {
    int x0;
    int x4;
    int x8;
    int channels;
    int rate;
    char pad20[76];
    cd_conf();
};
__asm__(".set _ZN7cd_confC1Ev, FUN_080e0280");

struct NvToc;

struct cd_demux {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual int SetSpeed(long long pos, float speed);
    virtual void v15();
    virtual int GetConf(cd_conf *c);
    virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual int Configure(void *a, int c);
    virtual int GetInfo(NvToc *toc);
};

struct cd_clock {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual int SetRate(float speed);
};

struct NvTocVec {
    long long *s;
    long long *f;
    long long *e;
    unsigned size() const { return f - s; }
};

struct NvToc {
    long long total;
    NvTocVec starts;
    NvTocVec lens;
    void reset() __asm__("FUN_081a2840");
};


struct cd_queue {
    char pad[40];
    int Start(cd_conf *conf) __asm__("FUN_080e0620");
};

struct NvCdda {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual int PlayTrack(unsigned n);
    char pad4[28];
    NvPtr<cd_clock> clock;
    NvPtr<cd_demux> demux;
    cd_queue q;
    NvToc toc;
    char pad70[28];
    cd_conf conf;
    int open;
    int cur;
    long long start __attribute__((packed));
    long long pos __attribute__((packed));
    float speed;
    float saved;
    cd_tracer *tracer;
    int ctx;
    int configure(void *a, unsigned track, int c) __asm__("FUN_0810ab40");
    void reset_pos()
    {
        *(volatile __typeof__(pos) *)&pos = 0;
        saved = 0.0f;
        *(volatile __typeof__(speed) *)&speed = 0.0f;
        start = 0x7fffffffffffffffLL;
    }
};

int NvCdda::configure(void *a, unsigned track, int c)
{
    cd_scope s(tracer, ctx, 3);
    open = 0;
    toc.reset();
    NvPtr<cd_demux> &d = demux;
    if (!d.m_pT) {
        nv_trace_print(nv_trace_get(), 1, s_not_open);
        return 0x8000000a;
    }
    int r = d->Configure(a, c);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_demux_cfg);
        return r;
    }
    r = d->GetInfo(&toc);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_demux_info);
        return r;
    }
    if (track >= toc.starts.size()) {
        nv_trace_print(nv_trace_get(), 1, s_bad_track);
        return 0x8000000f;
    }
    cd_conf *p = &conf;
    cd_conf tmp;
    memcpy(p, &tmp, 94);
    r = demux->GetConf(&conf);
    if (!conf.channels || !conf.rate)
        { return 0x80000018; }
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_no_conf);
        return r;
    }
    if (r == 0) {
        r = q.Start(&conf);
        __asm__ ("" : "+r" (r));
        if (__builtin_expect(NV_FAILED(r), 0)) {
            nv_trace_print(nv_trace_get(), 1, s_no_cfg);
            return r;
        }
        open = 1;
    }
    reset_pos();
    demux->SetSpeed(pos, 1.0f);
    clock->SetRate(0.0f);
    return PlayTrack(track);
}
