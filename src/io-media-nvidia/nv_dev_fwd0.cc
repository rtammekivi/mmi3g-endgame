/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

int fo_a_9c0(char *p, int a) __asm__("FUN_080de9c0");
int fo_b_5e0(char *p, int a) __asm__("FUN_080e05e0");
int fo_a_ba0(char *p, int a) __asm__("FUN_080deba0");

int fo_dev_7520(fo_dev *const d, int a) __asm__("FUN_08187520");
int fo_dev_7520(fo_dev *const d, int a)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 0);
    return fo_a_9c0(d->a, a);
}

int fo_dev_7660(fo_dev *const d, int a) __asm__("FUN_08187660");
int fo_dev_7660(fo_dev *const d, int a)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 1);
    return fo_b_5e0(d->b, a);
}

int fo_dev_77a0(fo_dev *const d, int a) __asm__("FUN_081877a0");
int fo_dev_77a0(fo_dev *const d, int a)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 2);
    return fo_a_ba0(d->a, a);
}
