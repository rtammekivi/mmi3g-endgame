/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern char vtA0905c910[] __asm__("d_09989878");
extern char vtB0905c910[] __asm__("d_099898fc");
void dq0905c910(char *) __asm__("FUN_0905bdf8");
void dp0905c910(char *) __asm__("FUN_0906bf40");
void db0905c910(char *) __asm__("FUN_086fdc78");
void del0905c910(void *) __asm__("FUN_0807e414");
void f0905c994(char *self) __asm__("FUN_0905c994");
void f0905c994(char *self)
{
    char *vt = vtA0905c910;
    *(char **)self = vt;
    *(char **)(self + 4) = vt + 92;
    char *p = self + 0x94;
    *(char **)p = vt + 112;
    char *q = self + 0xa4;
    *(char **)q = vtB0905c910;
    dq0905c910(q);
    dp0905c910(p);
    db0905c910(self);
    del0905c910(self);
}


extern char vtA0905df1c[] __asm__("d_0998a760");
extern char vtB0905df1c[] __asm__("d_0998a7e4");
void dq0905df1c(char *) __asm__("FUN_0905d85c");
void dp0905df1c(char *) __asm__("FUN_0906f554");
void db0905df1c(char *) __asm__("FUN_086fdc78");
void del0905df1c(void *) __asm__("FUN_0807e414");
void f0905dfa0(char *self) __asm__("FUN_0905dfa0");
void f0905dfa0(char *self)
{
    char *vt = vtA0905df1c;
    *(char **)self = vt;
    *(char **)(self + 4) = vt + 92;
    char *p = self + 0x94;
    *(char **)p = vt + 112;
    char *q = self + 0xa4;
    *(char **)q = vtB0905df1c;
    dq0905df1c(q);
    dp0905df1c(p);
    db0905df1c(self);
    del0905df1c(self);
}


extern const CHBTraceInfo ti0905cb10 __asm__("d_09d7dfa4");
void *a0905cb10(char *) __asm__("FUN_086fd11c");
int b0905cb10(void *) __asm__("FUN_0906ee14");
void c0905cb10(char *) __asm__("FUN_0905caf4");
struct P0905cb10 {
    char m_0[56];
    int m_56;
};
void f0905cb10(char *self) __asm__("FUN_0905cb10");
void f0905cb10(char *self)
{
    CHBTrace t(&ti0905cb10);
    P0905cb10 *p = (P0905cb10 *)(self + 124);
    p->m_56 = b0905cb10(a0905cb10(self));
    c0905cb10(self + 0xa4);
}


extern const CHBTraceInfo ti0905cb74 __asm__("d_09d7df98");
extern const char fmt0905cb74[] __asm__("s_0998a83c");
int a0905cb74(char *) __asm__("FUN_086fcfd8");
void b0905cb74(void *) __asm__("FUN_0906ee40");
void f0905cb74(char *self) __asm__("FUN_0905cb74");
void f0905cb74(char *self)
{
    CHBTrace t(&ti0905cb74);
    int v = a0905cb74(self);
    P0905cb10 *p = (P0905cb10 *)(self + 124);
    t.info(fmt0905cb74, v);
    if (p->m_56)
        b0905cb74((void *)p->m_56);
}

