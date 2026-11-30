/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 fprintf=0x0804557c */
#include "nv_dev_fwd.h"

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

struct fo_clk {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual int set(int a, float f);
};

int fo_s_a00(char *p, int a, int b, int c) __asm__("FUN_081a0a00");

static inline bool NV_FAILED(int r) { return r < 0; }

int fo_dev_a000(fo_dev *const d, int a, int b, int c, int e) __asm__("FUN_0818a000");
int fo_dev_a000(fo_dev *const d, int a, int b, int c, int e)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 23);
    if (__builtin_expect(d->x18 != 0, 0))
        return 0x8000002b;
    int r = (*(NvPtr<fo_clk> *)d->p3e0)->set(1, (float)e * (1.0f / 65536));
    if (NV_FAILED(r))
        return r;
    r = fo_s_a00(d->sub, a, b, c);
    if (NV_FAILED(r))
        return r;
    d->x18 = 1;
    return 0;
}
