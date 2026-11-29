/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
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
void dsp_iface_trace_tcf(void) __asm__("FUN_08142720");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

#define NV_TRACE_GET(g, t) \
    ({ \
        if (__builtin_expect(*g == 0, 0)) { \
            t->x0 = 1; \
            t->x4 = 0; \
            t->level = 3; \
            t->size = 0x2000; \
            t->buf = (char *)_Znaj(0x2000); \
            *g = 1; \
            atexit(dsp_iface_trace_tcf); \
        } \
        &nv_trace_obj; \
    })

extern const char s_crashing_dsp[] __asm__("s_082b36b4");
extern const char s_done[] __asm__("s_082b36cc");

int dsp_crash(void *d) __asm__("FUN_08145900");

struct DspIface {
    char pad[184];
    void *dsp;
};

int dsp_iface_crash(DspIface *d) __asm__("FUN_081422c0");
int dsp_iface_crash(DspIface *const d)
{
    register char *g __asm__("r9") = &nv_trace_guard;
    register nv_trace *t __asm__("r10") = &nv_trace_obj;
    nv_trace_print(NV_TRACE_GET(g, t), 3, s_crashing_dsp);
    dsp_crash(d->dsp);
    nv_trace_print(NV_TRACE_GET(g, t), 3, s_done);
    return 0;
}
