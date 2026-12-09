/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" {
int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
}

void nv_cdda_trace_tcf(void) __asm__("FUN_0810d980");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_not_cfg[] __asm__("s_082b113c");
static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        nv_trace *t = &nv_trace_obj;
        unsigned n = 0x2000;
        __asm__ ("" : "+r" (n));
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = n;
        t->buf = (char *)_Znaj(n);
        nv_trace_guard = 1;
        atexit(nv_cdda_trace_tcf);
    }
    return &nv_trace_obj;
}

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


struct cd_llvec {
    long long *s;
    long long *f;
    long long *e;
    cd_llvec &assign(const cd_llvec &x) __asm__("FUN_0810dce0");
};

struct cd_toc {
    long long total;
    cd_llvec starts;
    cd_llvec ends;
};

struct NvCdda {
    void *vt;
    char pad4[76];
    cd_toc toc;
    char pad112[0x10c - 112];
    cd_tracer *tracer;
    int ctx;
    int get_toc(cd_toc *out) __asm__("FUN_0810b320");
};

int NvCdda:: get_toc(cd_toc *out)
{
    cd_scope s(tracer, ctx, 4);
    long long *tot = &toc.total;
    if (*tot == 0) {
        nv_trace_print(nv_trace_get(), 1, s_not_cfg);
        return 0x8000000a;
    }
    if (!out)
        return 0x8000000e;
    out->total = *tot;
    out->starts.assign(toc.starts);
    out->ends.assign(toc.ends);
    return 0;
}
