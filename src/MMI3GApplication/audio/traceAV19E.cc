/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo tiW __asm__("d_09cdc23c");
extern const char nmW[] __asm__("s_09518394");
extern const char m08438870[] __asm__("s_095187c0");
extern const char m0843a610[] __asm__("s_09518c98");
extern const char m0843a830[] __asm__("s_09518d54");
extern const char m08437b7c[] __asm__("s_09518510");
extern const char m08437c04[] __asm__("s_09518548");
extern char o60[] __asm__("d_09cdc060");
extern char o50[] __asm__("d_09cdc050");
extern char o34[] __asm__("d_09cdc034");
extern char o24[] __asm__("d_09cdc024");
extern char o14[] __asm__("d_09cdc014");
void *getp(const char *) __asm__("FUN_0844e978");
void pa(void *, int) __asm__("FUN_0844eb5c");
void pb(void *, int, int) __asm__("FUN_0844eb94");
void pc(void *) __asm__("FUN_0844e9a4");
void rd(char *, char *, int *) __asm__("FUN_0807c07c");
void g08438830(char *) __asm__("FUN_08438830");
void g0843a49c(char *) __asm__("FUN_0843a49c");
void f08438870(char *self) __asm__("FUN_08438870");
void f0843a610(char *self) __asm__("FUN_0843a610");
void f0843a830(char *self, int x) __asm__("FUN_0843a830");
int f08437b7c() __asm__("FUN_08437b7c");
int f08437c04() __asm__("FUN_08437c04");

struct S08438870 {
    char m_pad[0x154];
    int m_154;
};

void f08438870(char *self)
{
    CHBTrace t(&tiW);
    t.info(m08438870);
    g08438830(self + 0x144);
    ((S08438870 *)self)->m_154 = 0;
}

void f0843a610(char *self)
{
    CHBTrace t(&tiW);
    t.info(m0843a610);
    g0843a49c(self);
}

void f0843a830(char *self, int x)
{
    CHBTrace t(&tiW);
    t.info(m0843a830, x);
    g0843a49c(self);
}

int f08437b7c()
{
    CHBTrace t(&tiW);
    t.info(m08437b7c);
    int v = -1;
    rd(o60, o50, &v);
    void *p = getp(nmW);
    pa(p, v);
    pc(p);
    return 0;
}

int f08437c04()
{
    CHBTrace t(&tiW);
    t.info(m08437c04);
    int v = -1;
    rd(o34, o24, &v);
    int w = -1;
    rd(o34, o14, &w);
    void *p = getp(nmW);
    pb(p, (unsigned short)v, (unsigned short)w);
    pc(p);
    return 0;
}
