/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: atexit=0x08045b1c _Znaj=0x08044fdc fprintf=0x0804557c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" int fprintf(void *f, const char *fmt, ...);

extern const char s_m_pt[] __asm__("s_082b0fc4");
extern const char s_assert[] __asm__("s_082b0ec4");
extern const char s_nvptr_h[] __asm__("s_082b0f14");

#define NV_STDERR ((void *)0x08380678)

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
};

template <class T> struct NvRelPtr {
    union { T *m_pT; };
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
    void release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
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
    cd_scope(cd_tracer *tr, int c, int id) : code(11), ctx(c)
    {
        *(int *)&t = (int)tr;
        if (t && ctx != -1)
            t->Log(ctx, id);
    }
    ~cd_scope()
    {
        if (t && ctx != -1)
            t->Log(ctx, code);
    }
};

struct fp_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern fp_trace cd_trace_obj __asm__("d_083807ac");
extern char cd_trace_guard __asm__("d_0838079c");
extern "C" int atexit(void (*f)(void));
void cd_trace_tcf(void) __asm__("FUN_0810d980");
void cd_trace_print(fp_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
extern const char s_not_opened[] __asm__("s_082b1158");
extern const char s_start_failed[] __asm__("s_082b1170");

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

static inline fp_trace *cd_trace_get(void)
{
    if (cd_trace_guard == 0) {
        new (&cd_trace_obj, nv_place()) NvTraceInit;
        cd_trace_guard = 1;
        atexit(cd_trace_tcf);
    }
    return &cd_trace_obj;
}

struct cd_demux {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual int Start();
};

struct cd_sink {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11();
    virtual int Seek(long long pos, long long b);
};

struct NvCdda {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual int Close();
    char pad4[20];
    union { int open; };
    char pad28[4];
    NvPtr<cd_sink> sink;
    NvPtr<cd_demux> demux;
    char enc[0xf4 - 40];
    long long pos;
    long long start;
    char pad104[0x10c - 0x104];
    cd_tracer *tracer;
    int ctx;
    int play() __asm__("FUN_0810b560");
};

int NvCdda::play()
{
    cd_scope s(tracer, ctx, 5);
    if (__builtin_expect(!demux.m_pT, 1)) {
        cd_trace_print(cd_trace_get(), 1, s_not_opened);
        return 0x8000000a;
    }
    Close();
    sink->Seek(start, 0);
    int r = demux->Start();
    if (__builtin_expect(r < 0, 1)) {
        cd_trace_print(cd_trace_get(), 1, s_start_failed);
        return r;
    }
    open = 1;
    pos = 0x7fffffffffffffffLL;
    return 0;
}
