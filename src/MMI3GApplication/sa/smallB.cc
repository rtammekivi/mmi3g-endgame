/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern char vtA09059dbc[] __asm__("d_099868c8");
extern char vtB09059dbc[] __asm__("d_0998694c");
void dq09059dbc(char *) __asm__("FUN_09058128");
void dp09059dbc(char *) __asm__("FUN_09066958");
void db09059dbc(char *) __asm__("FUN_086fdc78");
void del09059dbc(void *) __asm__("FUN_0807e414");
void f09059e40(char *self) __asm__("FUN_09059e40");
void f09059e40(char *self)
{
    char *vt = vtA09059dbc;
    *(char **)self = vt;
    *(char **)(self + 4) = vt + 92;
    char *p = self + 0x94;
    *(char **)p = vt + 112;
    char *q = self + 0xa4;
    *(char **)q = vtB09059dbc;
    dq09059dbc(q);
    dp09059dbc(p);
    db09059dbc(self);
    del09059dbc(self);
}

extern const CHBTraceInfo ti09059fbc __asm__("d_09d7df04");
void *a09059fbc(char *) __asm__("FUN_086fd11c");
int b09059fbc(void *) __asm__("FUN_0906b4c4");
void c09059fbc(char *) __asm__("FUN_09059fa0");
struct P09059fbc {
    char m_0[56];
    int m_56;
};
void f09059fbc(char *self) __asm__("FUN_09059fbc");
void f09059fbc(char *self)
{
    CHBTrace t(&ti09059fbc);
    P09059fbc *p = (P09059fbc *)(self + 124);
    p->m_56 = b09059fbc(a09059fbc(self));
    c09059fbc(self + 0xa4);
}

extern const CHBTraceInfo ti0905a020 __asm__("d_09d7def8");
extern const char fmt0905a020[] __asm__("s_09989964");
int a0905a020(char *) __asm__("FUN_086fcfd8");
void b0905a020(void *) __asm__("FUN_0906b508");
void f0905a020(char *self) __asm__("FUN_0905a020");
void f0905a020(char *self)
{
    CHBTrace t(&ti0905a020);
    int v = a0905a020(self);
    P09059fbc *p = (P09059fbc *)(self + 124);
    t.info(fmt0905a020, v);
    if (p->m_56)
        b0905a020((void *)p->m_56);
}

extern const CHBTraceInfo ti0905cdc4 __asm__("d_09d7df8c");
int g0905cdc4(void *) __asm__("FUN_0906edf8");
int f0905cdc4(void *self, void *p) __asm__("FUN_0905cdc4");
int f0905cdc4(void *self, void *p)
{
    CHBTrace t(&ti0905cdc4);
    return g0905cdc4(p);
}

void *new0905e66c(unsigned) __asm__("FUN_0807e738");
void ctor0905e66c(void *, char *, int, int) __asm__("FUN_0905f7c8");
void snd0905e66c(void *, void *) __asm__("FUN_0806ebec");
void f0905e66c(void *self, int *p) __asm__("FUN_0905e66c");
void f0905e66c(void *self, int *p)
{
    char *m = (char *)new0905e66c(80);
    if (m)
        ctor0905e66c(m, (char *)p + 8, 0x205, *p);
    *(int *)(m + 40) = p[1];
    snd0905e66c(self, m);
}

