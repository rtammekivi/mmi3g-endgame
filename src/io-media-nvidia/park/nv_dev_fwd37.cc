/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-crossjumping */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "../nv_dev_fwd.h"

int fo_dev_b4c0(fo_dev *const d, int a, int *out) __asm__("FUN_0818b4c0");
int fo_dev_b4c0(fo_dev *const d, int a, int *out)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 37);
    int v;
    int r = d->iface->get(a, &v);
    if (__builtin_expect(r < 0, 1))
        return r;
    *out = v;
    return 0;
}
