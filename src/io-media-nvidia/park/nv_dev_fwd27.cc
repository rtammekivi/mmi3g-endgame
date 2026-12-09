/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "../nv_dev_fwd.h"

struct fo_ctl {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4() throw();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9() throw();
    virtual void v10(); virtual void v11() throw();
    virtual int ctl(int a, int b, int c, int d, int e);
};

int fo_dev_a620(fo_dev *const d, int a) __asm__("FUN_0818a620");
int fo_dev_a620(fo_dev *const d, int a)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 27);
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    register __typeof__(0) k_0 __asm__("r13") = 0;
    register int k_o __asm__("r1") = (int)&((__typeof__(*d) *)k_0)->p3e0;
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    register __typeof__(1) k_1 __asm__("r7") = 1;
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    return (*(NvPtr<fo_ctl> *)(*(__typeof__(d->p3e0) *)((char *)d + k_o)))->ctl(a, k_0, k_1, 0x4650, k_0);
}
