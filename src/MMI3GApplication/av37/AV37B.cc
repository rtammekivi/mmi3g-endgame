/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN3W37C1Ev=0x08609ac0 _ZN3W37C1EPKc=0x08609af8 _ZN3W37D1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct W37 {
    W37();
    W37(const char *s);
    ~W37();
    int ok() __asm__("FUN_08609c70");
    const char *c_str() __asm__("FUN_08609c86");
    W37 &assign(const W37 &o) __asm__("FUN_08609dd0");
    char m_[12];
};
W37 plus37(const W37 &, const W37 &) __asm__("FUN_08609c98");
W37 conv37(W37 &) __asm__("FUN_086e34c8");
int step37(W37 &, const W37 &, int) __asm__("FUN_086e37c4");

extern const char s1_0860b444[] __asm__("s_095a5b40");
extern const char s2_0860b444[] __asm__("s_095a5b48");
char *g0860b444() __asm__("FUN_08681224");
char *h0860b444(char *) __asm__("FUN_08677a48");
int cat0860b444(W37 &, const W37 &) __asm__("FUN_08609df0");
int num0860b444(int, int) __asm__("FUN_086e3d10");
W37 get0860b444(char *, const W37 &, const W37 &) __asm__("FUN_086e149c");

signed char f0860b444(const W37 &self) __asm__("FUN_0860b444");
signed char f0860b444(const W37 &self)
{
    char *p = h0860b444(g0860b444());
    W37 a;
    signed char n = 0;
    do {
        n++;
        {
            W37 b;
            num0860b444(cat0860b444(b, W37(s1_0860b444)), n);
            a.assign(get0860b444(p, W37(s2_0860b444), b));
            a.assign(conv37(a));
        }
        if (a.ok())
            break;
    } while (step37(a, self, 0) == -1);
    if (a.ok())
        n = -1;
    return n;
}

extern const CHBTraceInfo ti0860b558 __asm__("d_09ce3138");
extern const char l0860b558[] __asm__("s_095a5b60");
extern const char m0860b558[] __asm__("s_095a5a88");
extern const char d0860b558[] __asm__("s_095a5b64");
int g0860b558(W37 *) __asm__("FUN_0860b444");

int f0860b558(const W37 &self, const W37 &a) __asm__("FUN_0860b558");
int f0860b558(const W37 &self, const W37 &a)
{
    CHBTrace t(&ti0860b558);
    W37 x = plus37(plus37(plus37(plus37(W37(l0860b558), self), W37(m0860b558)), a), W37(l0860b558));
    x.assign(conv37(x));
    int r = g0860b558(&x);
    if (r == -1) {
        x.assign(plus37(plus37(W37(l0860b558), self), W37(l0860b558)));
        x.assign(conv37(x));
        r = g0860b558(&x);
        if (r == -1)
            r = 1;
    }
    if (t.isEnabled(64))
        t.debug(d0860b558, ((W37 &)self).c_str(), r);
    return r;
}
