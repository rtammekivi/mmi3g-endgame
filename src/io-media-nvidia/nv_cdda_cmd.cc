/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c fprintf=0x0804557c */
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
int fprintf(void *f, const char *fmt, ...);
}

void nv_cdda_trace_tcf(void) __asm__("FUN_0810d980");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_m_pt[] __asm__("s_082b0fc4");
extern const char s_assert[] __asm__("s_082b0ec4");
extern const char s_nvptr_h[] __asm__("s_082b0f14");
extern const char s_not_open[] __asm__("s_082b1158");

#define NV_STDERR ((void *)0x08380678)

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
        atexit(nv_cdda_trace_tcf);
    }
    return &nv_trace_obj;
}

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
};

struct NvCddaDev;
struct NvCddaDevVt {
    void *v[25];
    int (*f25)(NvCddaDev *d, int a, int b, int c);
};
struct NvCddaDev {
    NvCddaDevVt *vt;
    int F25(int a, int b, int c) { return vt->f25(this, a, b, c); }
};

struct NvCdda {
    void *vt;
    char pad4[32];
    NvPtr<NvCddaDev> dev;
};

int nv_cdda_f11(NvCdda *c, int a, int b, int d) __asm__("FUN_0810baa0");
int nv_cdda_f11(NvCdda *c, int a, int b, int d)
{
    if (__builtin_expect(!c->dev.m_pT, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_not_open);
        return 0x8000000a;
    }
    return c->dev->F25(a, b, d);
}
