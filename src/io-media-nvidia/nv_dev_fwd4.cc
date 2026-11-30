/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

int fo_c_0e0(char *p) __asm__("FUN_081930e0");
int fo_b_4c0(char *p) __asm__("FUN_080e04c0");
int fo_a_880(char *p) __asm__("FUN_080de880");
int fo_s_940(char *p) __asm__("FUN_081a0940");

int fo_dev_7c40(fo_dev *const d) __asm__("FUN_08187c40");
int fo_dev_7c40(fo_dev *const d)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 4);
    fo_c_0e0(d->c);
    fo_b_4c0(d->b);
    fo_a_880(d->a);
    fo_s_940(d->sub);
    if (d->iface) {
        d->iface->release();
        d->iface = 0;
    }
    d->x1c = 0;
    return 0;
}
