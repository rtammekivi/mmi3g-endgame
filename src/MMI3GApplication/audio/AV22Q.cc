/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Out22 {
    int m0;
    void reserve(int n) __asm__("FUN_0837d6bc");
    void begin(int a, int b) __asm__("FUN_09078ddc");
    void append(const unsigned char &v) __asm__("FUN_0832bf24");
};

extern const CHBTraceInfo t09078e98 __asm__("d_09d7e3a0");
void f09078e98(Out22 *o, const unsigned short *p) __asm__("FUN_09078e98");
void f09078e98(Out22 *o, const unsigned short *p)
{
    CHBTrace trace(&t09078e98);
    o->reserve(o->m0 + 10);
    o->begin(6, 2);
    for (char i = 1; i >= 0; i--) {
        unsigned char b = *p >> (i * 8);
        o->append(b);
    }
}

extern const CHBTraceInfo t09078f1c __asm__("d_09d7e394");
void f09078f1c(Out22 *o, const short *p) __asm__("FUN_09078f1c");
void f09078f1c(Out22 *o, const short *p)
{
    CHBTrace trace(&t09078f1c);
    o->reserve(o->m0 + 10);
    o->begin(2, 2);
    for (char i = 1; i >= 0; i--) {
        unsigned char b = *p >> (i * 8);
        o->append(b);
    }
}
