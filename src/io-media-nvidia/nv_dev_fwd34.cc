/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

int fo_a_b60(char *p) __asm__("FUN_080deb60");
int fo_a_ae0(char *p, int a, int b) __asm__("FUN_080deae0");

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
