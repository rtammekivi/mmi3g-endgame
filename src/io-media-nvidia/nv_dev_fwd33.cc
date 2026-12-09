/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 fprintf=0x0804557c */
#include "nv_dev_fwd.h"

int fo_a_b60(char *p) __asm__("FUN_080deb60");
int fo_a_ae0(char *p, int a, int b) __asm__("FUN_080deae0");

struct fo_clk {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual int set(float f);
};

int fo_dev_b0a0(fo_dev *const d, int a) __asm__("FUN_0818b0a0");
int fo_dev_b0a0(fo_dev *const d, int a)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 33);
    return (*(NvPtr<fo_clk> *)d->p3e0)->set((float)a * (1.0f / 65536));
}

int fo_dev_b240(fo_dev *const d) __asm__("FUN_0818b240");
int fo_dev_b240(fo_dev *const d)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 34);
    return fo_a_b60(d->a);
}

int fo_dev_b360(fo_dev *const d)
{
    return 0;
}

int fo_dev_b380(fo_dev *const d, int a, int b) __asm__("FUN_0818b380");
int fo_dev_b380(fo_dev *const d, int a, int b)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 36);
    return fo_a_ae0(d->a, a, b);
}

int fo_dev_b4c0(fo_dev *const d, int a, int *out) __asm__("FUN_0818b4c0");
int fo_dev_b4c0(fo_dev *const d, int a, int *out)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 37);
    int v[2];
    int r = d->iface->get(a, v);
    if (__builtin_expect(r < 0, 1))
        return r;
    *out = v[0];
    return 0;
}
