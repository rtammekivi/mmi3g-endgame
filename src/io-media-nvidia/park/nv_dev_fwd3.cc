/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc atexit=0x08045b1c */
#include "../nv_dev_fwd.h"

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};
extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");
extern "C" int atexit(void (*fn)(void));
extern "C" void *_Znaj(unsigned int n);
void nv_trace_tcf(void) __asm__("FUN_0818c180");
int nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
extern const char s_open_fmt[] __asm__("s_082b88b0");
extern const char s_open_arg[] __asm__("s_082b88b4");

static inline nv_trace *nv_trace_get()
{
    if (nv_trace_guard == 0) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nv_trace_tcf);
    }
    return &nv_trace_obj;
}

int fo_open_main(void *p, int a, unsigned char b, int *e) __asm__("FUN_081961c0");
int fo_open_alt(void *p, int a) __asm__("FUN_08198e60");
int fo_sub_bind(char *p, fo_iface *i) __asm__("FUN_081a0900");
int fo_a_bind(char *p, void *q, void *clk) __asm__("FUN_080de840");
int fo_a_fourcc(char *p, int f) __asm__("FUN_080dec20");
int fo_b_bind(char *p, void *q, void *clk) __asm__("FUN_080e04a0");
int fo_c_bind(char *p, void *q, void *clk) __asm__("FUN_081930a0");

struct fo_any;

static inline bool NV_FAILED(int r) { return r < 0; }

int fo_dev_78e0(fo_dev *const d, int a, unsigned char b, int c, int *e) __asm__("FUN_081878e0");
int fo_dev_78e0(fo_dev *const d, int a, unsigned char b, int c, int *e)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 3);
    int hr;
    d->x1c = c;
    e[0] = 0x20000;
    e[1] = 0x40000;
    d->trace.alt = 0;
    hr = fo_open_main(d->pad218 + 0x24, a, b, e + 2);
    if (NV_FAILED(hr)) {
        hr = fo_open_alt(d->pad218, a);
        if (NV_FAILED(hr))
            { return hr; }
        d->iface = (fo_iface *)d->pad218;
        d->trace.alt = 1;
        nv_trace_print(nv_trace_get(), 3, s_open_fmt, s_open_arg);
    } else
        { d->iface = (fo_iface *)(d->pad218 + 0x24); }
    hr = fo_sub_bind(d->sub, d->iface);
    if (hr)
        { return hr; }
    hr = fo_a_bind(d->a, d->pad0 + 12, ((NvPtr<fo_any> *)d->p3e0)->m_pT);
    if (hr)
        { return hr; }
    hr = fo_a_fourcc(d->a, 0x4745504d);
    if (hr)
        { return hr; }
    hr = fo_b_bind(d->b, d->pad0 + 16, ((NvPtr<fo_any> *)d->p3e0)->m_pT);
    if (hr)
        { return hr; }
    hr = fo_c_bind(d->c, d->pad0 + 20, ((NvPtr<fo_any> *)d->p3e0)->m_pT);
    if (hr)
        { return hr; }
    return 0;
}
