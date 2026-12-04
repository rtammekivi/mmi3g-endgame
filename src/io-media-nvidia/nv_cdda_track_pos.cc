/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZSt20__throw_out_of_rangePKc=0x08045cf0 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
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
extern const char s_bad_pos[] __asm__("s_082b1224");
extern const char s_range[] __asm__("s_082b1248");
extern const char s_pos_fail[] __asm__("s_082b1268");

namespace std {
void __throw_out_of_range(const char *s);
}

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

template <class P> struct NvIt {
    P cur;
    explicit NvIt(const P &i) : cur(i) {}
    long long &operator*() const { return *cur; }
    NvIt operator+(const int &n) const { return NvIt(cur + n); }
    const P &base() const { return cur; }
};

template <class P> inline int operator-(const NvIt<P> &a, const NvIt<P> &b)
{
    return a.base() - b.base();
}

struct NvTocVec {
    long long *s;
    long long *f;
    long long *e;
    typedef NvIt<long long *> iterator;
    typedef NvIt<const long long *> const_iterator;
    iterator begin() { return iterator(s); }
    const_iterator begin() const { return const_iterator(s); }
    const_iterator end() const { return const_iterator(f); }
    unsigned size() const { return unsigned(end() - begin()); }
    long long &operator[](unsigned n) { return *(begin() + n); }
    void range_check(unsigned n) const
    {
        if (n >= size())
            std::__throw_out_of_range(s_range);
    }
    long long &at(unsigned n)
    {
        range_check(n);
        return (*this)[n];
    }
};

struct NvCdda {
    void *vt;
    char pad4[76];
    long long total;
    NvTocVec starts;
    NvTocVec lens;
    char pad70[128];
    union {
        unsigned cur;
    };
    char padf4[24];
    cd_tracer *tracer;
    int ctx;
    int seek(long long t, int flag) __asm__("FUN_0810cce0");
    int seek_pos(long long t) __asm__("FUN_0810c700");
};

int NvCdda:: seek_pos(long long t)
{
    cd_scope s(tracer, ctx, 8);
    long long *tot = &total;
    if (*tot == 0) {
        nv_trace_print(nv_trace_get(), 1, s_not_cfg);
        return 0x8000000a;
    }
    if (t < 0 || t >= lens.at(cur)) {
        nv_trace_print(nv_trace_get(), 1, s_bad_pos);
        return 0x8000000f;
    }
    int hr = seek(t + starts.at(cur), 0);
    if (__builtin_expect(hr < 0, 1)) {
        nv_trace_print(nv_trace_get(), 1, s_pos_fail);
        return hr;
    }
    return 0;
}
