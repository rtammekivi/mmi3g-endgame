/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

int fo_dev_7e00(fo_dev *const d, int a, int b) __asm__("FUN_08187e00");
int fo_dev_7e00(fo_dev *const d, int a, int b)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 5);
    return d->iface->f15(a, b);
}

int fo_dev_7f40(fo_dev *const d, int a, unsigned n, int c) __asm__("FUN_08187f40");
int fo_dev_7f40(fo_dev *const d, int a, unsigned n, int c)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 6);
    unsigned long long got;
    int r = d->iface->read(a, (unsigned long long)n * 0x800, 0x800, c, &got);
    if (__builtin_expect(r < 0, 1))
        return r;
    if (__builtin_expect(got != 0x800, 0))
        return 0x8000000b;
    return 0;
}

int fo_dev_8140(fo_dev *const d)
{
    return 0;
}
