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
        atexit(dsp_iface_trace_tcf);
    }
    return &nv_trace_obj;
}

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
    nv_trace_print(nv_trace_get(), 3, s_crashing_dsp);
    dsp_crash(d->dsp);
    nv_trace_print(nv_trace_get(), 3, s_done);
    return 0;
}
