/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

struct fo_vreq {
    int x0;
    int x4;
    int x8;
    char pad[0x440 - 12];
    int fourcc;
    int x444;
    char tail[0x20];
    fo_vreq();
};
__asm__(".set _ZN7fo_vreqC1Ev, FUN_080de5a0");

int fo_a_close(char *p) __asm__("FUN_080de8c0");
int fo_c_close(char *p) __asm__("FUN_08193120");
int fo_a_start(char *p, fo_vreq *r) __asm__("FUN_080dea00");
int fo_vinfo_a(fo_dev *d, int a, int b, fo_vreq *r) __asm__("FUN_0818bac0");

int fo_dev_8160(fo_dev *const d, int a, int b, int c, int e) __asm__("FUN_08188160");
int fo_dev_8160(fo_dev *const d, int a, int b, int c, int e)
{
    register fo_tracer *tr __asm__("r4") = d->trace.tracer;
    fo_scope_r s(tr, d->trace.ctx, 8);
    if (__builtin_expect(a == 0, 0))
        return 0;
    fo_vreq r;
    r.fourcc = 0x4745504d;
    r.x0 = 1;
    r.x444 = e;
    if (__builtin_expect(!fo_vinfo_a(d, a, b, &r), 0))
        return 0x80000045;
    if (d->x18) {
        fo_a_close(d->a);
        fo_c_close(d->c);
    }
    switch (c) {
    case 0:
        r.x8 = c;
        break;
    case 1:
        r.x8 = c;
        break;
    case 2:
        r.x8 = c;
        break;
    default:
        return 0x8000000f;
    }
    return fo_a_start(d->a, &r);
}
