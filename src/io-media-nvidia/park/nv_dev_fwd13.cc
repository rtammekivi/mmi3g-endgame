/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "../nv_dev_fwd.h"

struct fo_conf {
    int type;
    int x4;
    int x8;
    int channels;
    int rate;
    int bits;
    char pad24[32];
    int f56;
    int f60;
    int f64;
    char pad68[28];
    fo_conf();
};
__asm__(".set _ZN7fo_confC1Ev, FUN_080e0280");

int fo_b_close(char *p) __asm__("FUN_080e0520");
int fo_b_start(char *p, fo_conf *c) __asm__("FUN_080e0620");

int fo_attr_kind(const unsigned char *p) __asm__("FUN_0812cb20");
int fo_attr_bits(const unsigned char *p) __asm__("FUN_0812cb40");
int fo_attr_rate(const unsigned char *p) __asm__("FUN_0812cb80");

int fo_dev_8980(fo_dev *const d, int a, int b) __asm__("FUN_08188980");
int fo_dev_8980(fo_dev *const d, int a, int b)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 12);
    if (!a || !b)
        return 0;
    fo_conf c;
    c.type = 35;
    if (d->x18)
        fo_b_close(d->b);
    return fo_b_start(d->b, &c);
}

int fo_dev_8ba0(fo_dev *const d, const unsigned char *a) __asm__("FUN_08188ba0");
int fo_dev_8ba0(fo_dev *const d, const unsigned char *a)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 13);
    fo_conf c;
    if (!a)
        return 0;
    c.x4 = 1;
    int bits;
    switch (fo_attr_bits(a)) {
    case 0:
        bits = 16;
        break;
    case 1:
        bits = 20;
        break;
    case 2:
        bits = 24;
        break;
    default:
        bits = 0;
        break;
    }
    c.bits = bits;
    int rate;
    switch (fo_attr_rate(a)) {
    case 0:
        rate = 48000;
        break;
    case 1:
        rate = 96000;
        break;
    case 2:
        rate = 192000;
        break;
    case 8:
        rate = 44100;
        break;
    case 9:
        rate = 88200;
        break;
    case 10:
        rate = 176400;
        break;
    default:
        rate = 0;
        break;
    }
    c.rate = rate;
    c.channels = 2;
    int k = fo_attr_kind(a);
    if (k == 0) {
        c.type = 31;
        c.f60 = 1;
        c.f56 = 0;
        c.f64 = 1;
    } else if (__builtin_expect(k != 1, 0)) {
        return 0x8000000a;
    } else {
        c.type = 35;
    }
    if (d->x18)
        fo_b_close(d->b);
    return fo_b_start(d->b, &c);
}
