/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

int fo_c_d40(char *p) __asm__("FUN_08193d40");

int fo_dev_9980(fo_dev *const d) __asm__("FUN_08189980");
int fo_dev_9980(fo_dev *const d)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 19);
    return fo_c_d40(d->c);
}
