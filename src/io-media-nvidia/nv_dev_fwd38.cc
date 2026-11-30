/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

int fo_a_be0(char *p, int on) __asm__("FUN_080debe0");

int fo_dev_b6a0(fo_dev *const d, int mode) __asm__("FUN_0818b6a0");
int fo_dev_b6a0(fo_dev *const d, int mode)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 38);
    if (mode == 5)
        return fo_a_be0(d->a, 1);
    return fo_a_be0(d->a, 0);
}
