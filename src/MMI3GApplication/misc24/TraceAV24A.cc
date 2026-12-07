/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08427138 __asm__("d_09cdb948");
extern const char fmt08427138[] __asm__("s_0951065c");
extern const unsigned char cnt08427138 __asm__("d_095d00a8");
struct E08427138 {
    unsigned char a;
    unsigned char b;
    char pad[10];
};
extern const E08427138 tab08427138[] __asm__("d_09cf5a5c");

int f08427138(unsigned idx, unsigned char *p, unsigned char *q) __asm__("FUN_08427138");
int f08427138(unsigned idx, unsigned char *p, unsigned char *q)
{
    register int ok __asm__("r9") = 0;
    CHBTrace t(&ti08427138);
    t.info(fmt08427138, idx);
    if (cnt08427138 > idx) {
        ok = 1;
        *p = tab08427138[idx].a;
        *q = tab08427138[idx].b;
    }
    return ok;
}

extern const char sd08426b00[] __asm__("s_095100a8");
extern const char s0[] __asm__("s_095100f4");
extern const char s1[] __asm__("s_09510104");
extern const char s2[] __asm__("s_09510114");
extern const char s3[] __asm__("s_09510120");
extern const char s4[] __asm__("s_095100cc");
extern const char s5[] __asm__("s_095100e0");
extern const char s6[] __asm__("s_0951012c");
extern const char s7[] __asm__("s_09510144");
extern const char s8[] __asm__("s_09510160");
extern const char s9[] __asm__("s_09510174");
extern const char s10[] __asm__("s_09510188");
extern const char s11[] __asm__("s_0951019c");
extern const char s1023[] __asm__("s_095101b0");

const char *f08426b00(const int *p) __asm__("FUN_08426b00");
const char *f08426b00(const int *p)
{
    const char *r = sd08426b00;
    switch (*p) {
    case 0: r = s0; break;
    case 1: r = s1; break;
    case 2: r = s2; break;
    case 3: r = s3; break;
    case 4: r = s4; break;
    case 5: r = s5; break;
    case 6: r = s6; break;
    case 7: r = s7; break;
    case 8: r = s8; break;
    case 9: r = s9; break;
    case 10: r = s10; break;
    case 11: r = s11; break;
    case 1023: r = s1023; break;
    }
    return r;
}
struct P08438564 {
    short a;
    short b;
    void init(const P08438564 &o) __asm__("FUN_08438564");
};
void P08438564::init(const P08438564 &o)
{
    a = o.a;
    b = o.b;
}
struct C08436eb4 {
    int f0;
    int f4;
    int f8;
    char b12, b13, b14;
    int f16;
    char b20, b21, b22;
    int f24;
    char b28;
    short s30;
    short s32;
    void init(int a, int b, int c, int d) __asm__("FUN_08436eb4");
};
void C08436eb4::init(int a, int b, int c, int d)
{
    b12 = 0;
    b13 = 0;
    f0 = b;
    f4 = a;
    f8 = c;
    b14 = 0;
    f16 = d;
    b20 = 0;
    b21 = 0;
    b22 = 0;
    f24 = 1;
    b28 = 0;
    s30 = 0;
    s32 = 0;
}
extern const CHBTraceInfo ti089b4d04 __asm__("d_09d08610");
int g089b4d04(char *, char *) __asm__("FUN_084767d4");
void h089b4d04(char *) __asm__("FUN_089b4994");
void f089b4d04(char *self) __asm__("FUN_089b4d04");
void f089b4d04(char *self)
{
    CHBTrace t(&ti089b4d04);
    register int k __asm__("r0") = 0x3c4;
    *(int *)(self + k) = 0;
    k -= 88;
    register char *o __asm__("r5") = *(char **)(self + k);
    k = 0x244;
    int v = *(int *)(o + k);
    k = 0x3c4;
    *(int *)(self + k) = v;
    g089b4d04(self + 0x388, o + 0x134);
    h089b4d04(self);
}
