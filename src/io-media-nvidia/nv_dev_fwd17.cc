/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

int fo_c_9a0(char *p, int a) __asm__("FUN_081939a0");

int fo_dev_95c0(fo_dev *const d, int a) __asm__("FUN_081895c0");
int fo_dev_95c0(fo_dev *const d, int a)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 17);
    return fo_c_9a0(d->c, a);
}
