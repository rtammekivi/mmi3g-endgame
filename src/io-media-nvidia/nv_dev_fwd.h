struct fo_tracer {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual int Log(int ctx, int code);
};

struct fo_scope {
    fo_tracer *t;
    int code;
    int ctx;
    fo_scope(fo_tracer *tr, int c, int id) : t(tr), code(39), ctx(c)
    {
        if (t && ctx != -1)
            t->Log(ctx, id);
    }
    ~fo_scope()
    {
        if (t && ctx != -1)
            t->Log(ctx, code);
    }
};

struct fo_scope_r {
    fo_tracer *t;
    int code;
    int ctx;
    fo_scope_r(fo_tracer *tr, int c, int id) : t(tr), code(39), ctx(c)
    {
        if (t && ctx != -1)
            tr->Log(ctx, id);
    }
    ~fo_scope_r()
    {
        if (t && ctx != -1)
            t->Log(ctx, code);
    }
};

struct fo_trace_cfg {
    int pad;
    fo_tracer *tracer;
    int ctx;
    int alt;
};

struct fo_iface {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual int release(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual int get(int a, int *v); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual int read(int a, unsigned long long pos, unsigned long long len, int c, unsigned long long *got);
    virtual void v14();
    virtual int f15(int a, int b);
};

struct fo_dev {
    char pad0[24];
    int x18;
    int x1c;
    char sub[0x214 - 32];
    fo_iface *iface;
    char pad218[0x3e0 - 0x218];
    char p3e0[4];
    char a[0x400 - 0x3e4];
    char b[0x428 - 0x400];
    char c[0x117c - 0x428];
    fo_trace_cfg trace;
};

extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[] __asm__("0x08380678");
extern const char s_assert[] __asm__("s_082b8658");
extern const char s_nvptr_h[] __asm__("s_082b8678");
extern const char s_m_pt[] __asm__("s_082b88e8");

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(_Stderr, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
};
