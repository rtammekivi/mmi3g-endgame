/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 fprintf=0x0804557c */
#include "nv_dev_fwd.h"

struct fo_clk {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    virtual int stop();
};

int fo_s_980(char *p) __asm__("FUN_081a0980");
int fo_a_close(char *p) __asm__("FUN_080de8c0");
int fo_b_close(char *p) __asm__("FUN_080e0520");
int fo_c_close(char *p) __asm__("FUN_08193120");

struct fo_vobj {
    virtual void x0(); virtual void x1(); virtual void x2(); virtual void x3(); virtual void x4();
    virtual void x5(); virtual void x6(); virtual void x7(); virtual void x8(); virtual void x9();
    virtual void x10(); virtual void x11(); virtual void x12(); virtual void x13(); virtual void x14();
    virtual void x15(); virtual void x16(); virtual void x17(); virtual void x18(); virtual void x19();
    virtual void x20(); virtual void x21(); virtual void x22(); virtual void x23();
    virtual int v24();
};

int fo_dev_9ca0(fo_dev *const d) __asm__("FUN_08189ca0");
int fo_dev_9ca0(fo_dev *const d)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 21);
    int r = ((fo_vobj *)d)->v24();
    if (__builtin_expect(r < 0, 1))
        return r;
    return 0;
}

int fo_dev_9e20(fo_dev *const d) __asm__("FUN_08189e20");
int fo_dev_9e20(fo_dev *const d)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 22);
    if (!d->x18)
        return 0;
    (*(NvPtr<fo_clk> *)d->p3e0)->stop();
    fo_s_980(d->sub);
    fo_a_close(d->a);
    fo_b_close(d->b);
    fo_c_close(d->c);
    d->x18 = 0;
    return 0;
}
