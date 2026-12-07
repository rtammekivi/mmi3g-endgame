/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08793c88 __asm__("d_09cf8f14");
void callee08793c88(char *p, int a, int b, int c, int d) __asm__("FUN_087cbf98");
void f08793c88(char *self, int a, int b, int c, int d) __asm__("FUN_08793c88");

void f08793c88(char *self, int a, int b, int c, int d)
{
    CHBTrace trace(&trace08793c88);
    callee08793c88(self + 0x15c, a, b, c, d);
}

extern const CHBTraceInfo trace0879aef8 __asm__("d_09cf9214");
void callee0879aef8(char *p, int a, int b, int c, int d) __asm__("FUN_08793c88");
void f0879aef8(char *self, int a, int b, int c, int d) __asm__("FUN_0879aef8");

void f0879aef8(char *self, int a, int b, int c, int d)
{
    CHBTrace trace(&trace0879aef8);
    callee0879aef8(self + 48, a, b, c, d);
}

extern const CHBTraceInfo trace0879b00c __asm__("d_09cf9298");
extern const char fmt0879b00c[] __asm__("s_095fe660");
void callee0879b00c(char *p, const long long *a, const int *b) __asm__("FUN_08793e74");
void f0879b00c(char *self, const long long *a, const int *b) __asm__("FUN_0879b00c");

void f0879b00c(char *self, const long long *a, const int *b)
{
    CHBTrace trace(&trace0879b00c);
    trace.info(fmt0879b00c, *b, *a);
    callee0879b00c(self + 48, a, b);
}

struct Obj08793e74 {
    const char *const *m_vt;
};
struct Self08793e74 {
    char m_0[64];
    Obj08793e74 *m_64;
    int m_68;
};
extern const CHBTraceInfo trace08793e74 __asm__("d_09cf8f08");
extern const char fmt08793e74a[] __asm__("s_095f97c4");
extern const char fmt08793e74b[] __asm__("s_095f97f4");
void callA08793e74(char *p, const long long *a, int b) __asm__("FUN_08793834");
void callB08793e74(char *p, int a) __asm__("FUN_087cebac");
void f08793e74(Self08793e74 *self, const long long *a, const int *b) __asm__("FUN_08793e74");

void f08793e74(Self08793e74 *self, const long long *a, const int *b)
{
    CHBTrace trace(&trace08793e74);
    trace.info(fmt08793e74a, *b, *a);
    if (self->m_68) {
        char *p = (char *)self + 0x2fc;
        callA08793e74(p, a, *b);
        callB08793e74(p, self->m_68);
    } else {
        trace.error(fmt08793e74b);
        Obj08793e74 *o = self->m_64;
        ((void (**)(Obj08793e74 *, int))(*(char **)o + 64))[2](o, 0x80000004);
    }
}
