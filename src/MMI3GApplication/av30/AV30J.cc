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

extern const CHBTraceInfo ti0860d294 __asm__("d_09ce3138");
extern const char sa0860d294[] __asm__("s_095a5f64");
extern const char sb0860d294[] __asm__("s_095a5bd0");
extern const char sc0860d294[] __asm__("s_095a5c4c");
extern const char sd0860d294[] __asm__("s_095a5f78");
char *g0860d294() __asm__("FUN_08681224");
char *h0860d294(char *p) __asm__("FUN_08677a48");
int i0860d294(char *p, const W &w) __asm__("FUN_086e19e4");
int j0860d294(char *self) __asm__("FUN_0860d210");
W k0860d294(char *p, const W &a, const W &b) __asm__("FUN_086e149c");
void l0860d294(char *p, unsigned a, int b) __asm__("FUN_08718b30");
void m0860d294(char *p, int a, int b, int c, int e) __asm__("FUN_0860a070");

void f0860d294(char *self) __asm__("FUN_0860d294");
void f0860d294(char *self)
{
    CHBTrace trace(&ti0860d294);
    char *o = g0860d294();
    int v = i0860d294(h0860d294(o), W(sa0860d294));
    if (!j0860d294(self) && !v) {
        W r = k0860d294(h0860d294(o), W(sb0860d294), W(sc0860d294));
        if (trace.isEnabled(64))
            trace.debug(sd0860d294, r.c_str());
        char *q = self + 0x3a8;
        l0860d294(q, 0x80000004, 1);
        m0860d294(q, 3, 0x120004, 0, r.get());
        *(char *)(self + 0x728) = v;
    }
}
