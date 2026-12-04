/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c fprintf=0x0804557c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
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
extern const char s_not_opened[] __asm__("s_082b1158");
extern const char s_start_failed[] __asm__("s_082b1170");
extern const char s_pos_failed[] __asm__("s_082b1194");
extern const char s_speed_failed[] __asm__("s_082b11c0");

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
            t->Log(ctx, id);
    }
    ~cd_scope()
    {
        if (t && ctx != -1)
            t->Log(ctx, code);
    }
};

struct cd_demux {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual int Start();
    virtual void v9();
    virtual int Stop();
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual int SetSpeed(long long pos, float speed);
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual int Seek(long long t, int flags);
};

struct cd_clock {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5();
    virtual long long Time();
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual int Stop();
    virtual int Start(long long t, long long preroll);
    virtual int SetRate(float speed);
};

struct cd_queue {
    char pad[40];
    int Flush() __asm__("FUN_080e0520");
};

struct NvCdda {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual int Close();
    char pad4[20];
    int running;
    char pad28[4];
    NvPtr<cd_clock> clock;
    NvPtr<cd_demux> demux;
    cd_queue q;
    long long total;
    char pad58[0xf4 - 0x58];
    union { long long start __attribute__((packed)); };
    long long pos __attribute__((packed));
    union { float speed; };
    float saved;
    cd_tracer *tracer;
    int ctx;
    int set_speed(float speed) __asm__("FUN_0810bb60");
};

int NvCdda::set_speed(float sp)
{
    cd_scope s(tracer, ctx, 7);
    if (!demux.m_pT) {
        nv_trace_print(nv_trace_get(), 1, s_not_opened);
        return 0x8000000a;
    }
    if (sp == speed)
        return 0;
    if (speed == 0.0 && sp == saved) {
        speed = sp;
        clock->SetRate(sp);
        return 0;
    }
    if (sp == 0.0) {
        saved = speed;
        speed = sp;
        clock->SetRate(0.0f);
        return 0;
    }
    if (!running)
        return 1;
    if (sp > -1.0 && sp < 1.0)
        return 1;
    clock->Stop();
    demux->Stop();
    q.Flush();
    long long t = clock->Time();
    if (speed > 0.0 && start < t)
        t = start;
    else if (speed < 0.0 && start > t)
        t = start;
    if (t < 0)
        t = 0;
    long long *tot = &total;
    if (t >= *tot)
        return 1;
    speed = sp;
    int r = demux->Seek(t, 0);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_pos_failed);
        return r;
    }
    pos = t;
    if (speed >= 0.0)
        start = 0x7fffffffffffffffLL;
    else
        start = 0x8000000000000000LL;
    clock->Start(pos, 0);
    clock->SetRate(sp);
    r = demux->SetSpeed(pos, sp);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_speed_failed);
        return r;
    }
    r = demux->Start();
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_start_failed);
        Close();
        return r;
    }
    return 0;
}
