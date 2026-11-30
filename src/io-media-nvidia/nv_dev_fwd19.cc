/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 fprintf=0x0804557c */
#include "nv_dev_fwd.h"

int fo_c_d40(char *p) __asm__("FUN_08193d40");

extern const long long nv_time_invalid __asm__("d_082a6a18");

struct fo_rd {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15();
    virtual int read(char *p, long long t, int c, int e);
};

int fo_dev_9980(fo_dev *const d) __asm__("FUN_08189980");
int fo_dev_9980(fo_dev *const d)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 19);
    return fo_c_d40(d->c);
}

int fo_dev_9aa0(fo_dev *const d, unsigned a, unsigned b, int c, int e) __asm__("FUN_08189aa0");
int fo_dev_9aa0(fo_dev *const d, unsigned a, unsigned b, int c, int e)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 20);
    return (*(NvPtr<fo_rd> *)d->p3e0)->read(d->pad0 + 8, b ? (long long)(a + b) : nv_time_invalid, c, e);
}
