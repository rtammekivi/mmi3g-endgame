/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 atexit=0x08045b1c fprintf=0x0804557c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" {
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
extern const char s_avsync_failed[] __asm__("s_082b0fcc");
extern const char s_create_failed[] __asm__("s_082b0ffc");
extern const char s_open_demux_failed[] __asm__("s_082b1020");
extern const char s_open_audio_failed[] __asm__("s_082b1044");

#define NV_STDERR ((void *)0x08380678)

namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new(unsigned int n, const std::nothrow_t &) throw();
void operator delete(void *p, const std::nothrow_t &) throw();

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
    template <class U> NvPtr &operator=(U *p)
    {
        if (m_pT)
            m_pT->Release();
        m_pT = p;
        return *this;
    }
    T *get() { return m_pT; }
    bool operator!() { return m_pT == 0; }
    void Reset()
    {
        T *p = m_pT;
        if (p) {
            union U { T *q; char c; };
            ((U *)&m_pT)->q = 0;
            p->Release();
        }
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
    cd_scope(cd_tracer *tr, int c, int id) : t(tr), code(11), ctx(c)
    {
        if (t && ctx != -1)
            t->Log(ctx, id);
    }
    ~cd_scope()
    {
        if (t && ctx != -1)
            t->Log(ctx, code);
    }
};

struct cd_demux {
    virtual void v0();
    virtual int Release();
    virtual void v2(); virtual void v3();
    virtual int Open(void *cb);
    virtual int Close();
};

struct CFsReader : cd_demux {
    char pad[0x154 - 4];
    CFsReader();
};

__asm__(".set _ZN9CFsReaderC1Ev, FUN_081a2b20");

struct cd_clock {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual int Attach(void *cb);
    virtual int Detach(void *cb);
};

struct cd_queue {
    char pad[40];
    int Open(void *cb, cd_clock *clock) __asm__("FUN_080e04a0");
};

struct cd_cb {
    void *vt;
};

struct NvCdda {
    void *vt;
    char pad4[8];
    cd_cb vt12;
    cd_cb vt16;
    cd_cb vt20;
    int running;
    union { void *sink; };
    NvPtr<cd_clock> clock;
    NvPtr<cd_demux> demux;
    cd_queue q;
    char pad50[0x10c - 0x50];
    cd_tracer *tracer;
    int ctx;
    int open(void *sink) __asm__("FUN_0810a1c0");
};

int NvCdda::open(void *snk)
{
    cd_scope s(tracer, ctx, 0);
    sink = snk;
    int r = clock->Attach(&vt20);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_avsync_failed);
        sink = 0;
        return r;
    }
    demux = new (std::nothrow) CFsReader;
    if (!demux) {
        nv_trace_print(nv_trace_get(), 1, s_create_failed);
        clock->Detach(&vt20);
        sink = 0;
        return 0x80000010;
    }
    r = demux->Open(&vt16);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_open_demux_failed);
        demux.Reset();
        clock->Detach(&vt20);
        sink = 0;
        return r;
    }
    r = q.Open(&vt12, clock.get());
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_open_audio_failed);
        demux->Close();
        demux.Reset();
        clock->Detach(&vt20);
        sink = 0;
        return r;
    }
    running = 0;
    return 0;
}
