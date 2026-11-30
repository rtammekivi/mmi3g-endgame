/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

int fo_a_940(char *p) __asm__("FUN_080de940");
int fo_b_560(char *p) __asm__("FUN_080e0560");
int fo_c_200(char *p) __asm__("FUN_080e1200");

struct fo_obj {
    virtual void v0();
    virtual int v1();
};

fo_obj *fo_get(int a) __asm__("FUN_08106c60");

int fo_dev_adc0(fo_dev *const d) __asm__("FUN_0818adc0");
int fo_dev_adc0(fo_dev *const d)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 31);
    fo_a_940(d->a);
    fo_b_560(d->b);
    fo_c_200(d->c);
    return 0;
}

int fo_dev_af20(fo_dev *const d, int a) __asm__("FUN_0818af20");
int fo_dev_af20(fo_dev *const d, int a)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 32);
    fo_get(a)->v1();
    return 0;
}
