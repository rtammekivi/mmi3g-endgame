/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

struct fo_conf {
    int type;
    char pad[92];
    fo_conf();
};
__asm__(".set _ZN7fo_confC1Ev, FUN_080e0280");

int fo_b_close(char *p) __asm__("FUN_080e0520");
int fo_b_start(char *p, fo_conf *c) __asm__("FUN_080e0620");
int fo_afmt_fill(fo_dev *d, int a, fo_conf *c) __asm__("FUN_0818bfc0");

int fo_dev_84e0(fo_dev *const d, int a) __asm__("FUN_081884e0");
int fo_dev_84e0(fo_dev *const d, int a)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 9);
    if (__builtin_expect(a == 0, 0))
        return 0;
    fo_conf c;
    if (__builtin_expect(!fo_afmt_fill(d, a, &c), 0))
        return 0x80000045;
    if (d->x18)
        fo_b_close(d->b);
    return fo_b_start(d->b, &c);
}
