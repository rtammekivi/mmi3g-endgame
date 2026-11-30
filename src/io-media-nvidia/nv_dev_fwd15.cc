/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd.h"

int fo_a_b20(char *p, int a) __asm__("FUN_080deb20");

int fo_dev_9280(fo_dev *const d, int a) __asm__("FUN_08189280");
int fo_dev_9280(fo_dev *const d, int a)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 15);
    return fo_a_b20(d->a, a);
}

unsigned int fo_byte2(const unsigned int *w, int i) __asm__("FUN_081f8040");
unsigned int fo_byte1(const unsigned int *w, int i) __asm__("FUN_081f8060");
unsigned int fo_byte0(const unsigned int *w, int i) __asm__("FUN_081f8080");
struct fo_rgb {
    unsigned char c[3];
};

int fo_c_aa0(char *p, void *pal) __asm__("FUN_08193aa0");

int fo_dev_93c0(fo_dev *const d, const unsigned int *w) __asm__("FUN_081893c0");
int fo_dev_93c0(fo_dev *const d, const unsigned int *const w)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 16);
    unsigned char pal[16][3];
    for (unsigned i = 0; i < 16; i++) {
        pal[i][0] = fo_byte2(w, i);
        pal[i][1] = fo_byte1(w, i);
        pal[i][2] = fo_byte0(w, i);
    }
    return fo_c_aa0(d->c, pal);
}
