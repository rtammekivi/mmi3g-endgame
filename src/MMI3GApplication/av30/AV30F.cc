/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1WC1EPKc=0x08609af8 _ZN1WD1Ev=0x08609ae0 */
#include "CHBTrace.h"

struct W {
    W(const char *s);
    ~W();
    const char *c_str() __asm__("FUN_08609c86");
    int get() __asm__("FUN_08609d1c");
    char m_[12];
};

extern const CHBTraceInfo ti0860bcb8 __asm__("d_09ce3138");
extern const char si0860bcb8[] __asm__("s_095a5c2c");
extern const char sd0860bcb8[] __asm__("s_095a5c54");
extern const char se0860bcb8[] __asm__("s_095a5c74");
extern const char sa0860bcb8[] __asm__("s_095a5bd0");
extern const char sb0860bcb8[] __asm__("s_095a5c4c");
void sleep0860bcb8(int ms) __asm__("FUN_08080784");
char *g0860bcb8() __asm__("FUN_08681224");
char *h0860bcb8(char *p) __asm__("FUN_08677a48");
W i0860bcb8(char *p, const W &a, const W &b) __asm__("FUN_086e149c");
void j0860bcb8(char *p, int a, int b, int c, int e) __asm__("FUN_0860a070");
void k0860bcb8(char *p, unsigned a, int b) __asm__("FUN_08718b30");

void f0860bcb8(char *self, int x) __asm__("FUN_0860bcb8");
void f0860bcb8(char *self0, int x)
{
    register char *self __asm__("r13") = self0;
    __asm__("" : "+r"(self));
    CHBTrace trace(&ti0860bcb8);
    trace.info(si0860bcb8, x);
    unsigned char *cnt = (unsigned char *)(self + 0x728);
    ++*cnt;
    if (*cnt <= 19) {
        sleep0860bcb8(1000);
        char *p = h0860bcb8(g0860bcb8());
        W r = i0860bcb8(p, W(sa0860bcb8), W(sb0860bcb8));
        if (trace.isEnabled(64))
            trace.debug(sd0860bcb8, r.c_str(), *cnt);
        char *q = self + 0x3a8;
        j0860bcb8(q, 3, 0x120004, 0, r.get());
    } else {
        trace.error(se0860bcb8);
        k0860bcb8(self + 0x3a8, 0x80000004, 0);
    }
}
