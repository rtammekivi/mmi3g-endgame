/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

int fo_c_close(char *p) __asm__("FUN_08193120");
int fo_c_open(char *p, int v, int w, int h, int e) __asm__("FUN_081937c0");
int fo_a_get(char *p, int *v) __asm__("FUN_080deba0");

int fo_dev_8720(fo_dev *const d, int a, int b, int c, int e) __asm__("FUN_08188720");
int fo_dev_8720(fo_dev *const d, int a, int b, int c, int e)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 10);
    int h;
    if (a == 0)
        h = 480;
    else if (__builtin_expect(a == 1, 1))
        h = 576;
    else
        return 0x8000000f;
    if (d->x18)
        fo_c_close(d->c);
    int v;
    int r = fo_a_get(d->a, &v);
    if (r)
        return r;
    return fo_c_open(d->c, v, 720, h, e);
}

int fo_dev_8960(fo_dev *const d)
{
    return 0;
}
