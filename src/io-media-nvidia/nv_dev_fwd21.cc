/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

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
