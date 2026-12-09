/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

unsigned int fo_nib0(const unsigned int *w) __asm__("FUN_081f8160");
unsigned int fo_nib1(const unsigned int *w) __asm__("FUN_081f8180");
unsigned int fo_nib2(const unsigned int *w) __asm__("FUN_081f8120");
unsigned int fo_nib3(const unsigned int *w) __asm__("FUN_081f8140");
unsigned int fo_nib4(const unsigned int *w) __asm__("FUN_081f80e0");
unsigned int fo_nib5(const unsigned int *w) __asm__("FUN_081f8100");
unsigned int fo_nib6(const unsigned int *w) __asm__("FUN_081f80a0");
unsigned int fo_nib7(const unsigned int *w) __asm__("FUN_081f80c0");

struct fo_nibs {
    unsigned n0 : 4;
    unsigned n1 : 4;
    unsigned n2 : 4;
    unsigned n3 : 4;
    unsigned n4 : 4;
    unsigned n5 : 4;
    unsigned n6 : 4;
    unsigned n7 : 4;
};

union fo_nibs_u { fo_nibs n; unsigned int u; };

int fo_c_b60(char *p, int b, int c, int e, int f, int g, int h, const fo_nibs *n) __asm__("FUN_08193b60");

int fo_dev_9700(fo_dev *const d, int a, int b, int c, int e, int f, int g, int h, const unsigned int *const w)
    __asm__("FUN_08189700");
int fo_dev_9700(fo_dev *const d, int a, int b, int c, int e, int f, int g, int h, const unsigned int *const w)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 18);
    fo_nibs_u x;
    x.n.n0 = fo_nib7(w);
    x.n.n1 = fo_nib6(w);
    x.n.n2 = fo_nib5(w);
    x.n.n3 = fo_nib4(w);
    x.n.n4 = fo_nib3(w);
    x.n.n5 = fo_nib2(w);
    x.n.n6 = fo_nib1(w);
    x.n.n7 = fo_nib0(w);
    fo_nibs_u y;
    y.u = x.u;
    return fo_c_b60(d->c, b, c, e, f, g, h, &y.n);
}
