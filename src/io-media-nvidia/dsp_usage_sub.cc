/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);

struct fpm_lock {
    int d[2];
    fpm_lock(void *m);
    ~fpm_lock();
};
__asm__(".set _ZN8fpm_lockC1EPv, FUN_08165640");
__asm__(".set _ZN8fpm_lockD1Ev, FUN_08165740");

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void dsp_usage_trace_tcf(void) __asm__("FUN_080b09c0");

inline void *operator new(unsigned int, void *p) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf((char *)_Znaj(0x2000)) {}
};

static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj) NvTraceInit;
        nv_trace_guard = 1;
        atexit(dsp_usage_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const unsigned dsp_usage_sizes[] __asm__("d_082a6974");
extern const char s_usage_under[] __asm__("s_082a6948");

struct dsp_usage {
    int x0;
    unsigned cap;
    unsigned used;
    char lock[8];
    int Add(int kind);
    int Sub(int kind);
};

int dsp_usage::Sub(int kind)
{
    fpm_lock l(lock);
    if (used < dsp_usage_sizes[kind]) {
        nv_trace_print(nv_trace_get(), 3, s_usage_under);
        used = 0;
    } else {
        used -= dsp_usage_sizes[kind];
    }
    return 0;
}
__asm__(".global FUN_080b07a0\n.set FUN_080b07a0, _ZN9dsp_usage3SubEi");
