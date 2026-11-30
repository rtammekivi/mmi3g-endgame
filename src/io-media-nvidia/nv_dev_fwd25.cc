/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

int fo_s_b00(char *p) __asm__("FUN_081a0b00");
int fo_s_b40(char *p) __asm__("FUN_081a0b40");

int fo_dev_a3e0(fo_dev *const d) __asm__("FUN_0818a3e0");
int fo_dev_a3e0(fo_dev *const d)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 25);
    return fo_s_b00(d->sub);
}

int fo_dev_a500(fo_dev *const d) __asm__("FUN_0818a500");
int fo_dev_a500(fo_dev *const d)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 26);
    return fo_s_b40(d->sub);
}
