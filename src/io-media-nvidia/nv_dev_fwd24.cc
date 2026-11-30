/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

int fo_s_a00(char *p, int a, int b, int c) __asm__("FUN_081a0a00");

int fo_dev_a260(fo_dev *const d, int a, int b, int c) __asm__("FUN_0818a260");
int fo_dev_a260(fo_dev *const d, int a, int b, int c)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 24);
    if (__builtin_expect(d->x18 != 1, 0))
        return 0x8000002b;
    return fo_s_a00(d->sub, a, b, c);
}
