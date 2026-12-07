/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo tiW __asm__("d_09cdc23c");
extern const char nmW[] __asm__("s_09518394");
extern const char m08437948[] __asm__("s_0951849c");
extern char t0[] __asm__("d_09cdc178");
extern char n0[] __asm__("d_09cdc168");
extern char n1[] __asm__("d_09cdc158");
extern char n2[] __asm__("d_09cdc148");
extern char n3[] __asm__("d_09cdc138");
extern char n4[] __asm__("d_09cdc128");
extern char n5[] __asm__("d_09cdc118");
void *getp(const char *) __asm__("FUN_0844e978");
void pa(void *, const int &, const int &, const int &, unsigned char, unsigned short, unsigned short) __asm__("FUN_0844ea3c");
void pc(void *) __asm__("FUN_0844e9a4");
void rd(char *, char *, int *) __asm__("FUN_0807c07c");
int f08437948() __asm__("FUN_08437948");

int f08437948()
{
    CHBTrace t(&tiW);
    t.info(m08437948);
    int a = -1;
    int b = -1;
    int c = -1;
    int d = -1;
    int e = -1;
    int f = -1;
    rd(t0, n0, &a);
    rd(t0, n1, &b);
    rd(t0, n2, &c);
    rd(t0, n3, &d);
    rd(t0, n4, &e);
    rd(t0, n5, &f);
    void *p = getp(nmW);
    pa(p, (int)a, (int)b, (int)c, d, e, f);
    pc(p);
    return 0;
}

extern const char m08437a50[] __asm__("s_095184d8");
extern char u0[] __asm__("d_09cdc0fc");
extern char w0[] __asm__("d_09cdc0ec");
extern char w1[] __asm__("d_09cdc0dc");
extern char w2[] __asm__("d_09cdc0cc");
extern char w3[] __asm__("d_09cdc0bc");
extern char w4[] __asm__("d_09cdc0ac");
extern char w5[] __asm__("d_09cdc09c");
extern char w6[] __asm__("d_09cdc08c");
extern char w7[] __asm__("d_09cdc07c");
void pe(void *, unsigned short, unsigned char, unsigned short, unsigned char, const int &, unsigned char, unsigned short,
        unsigned short) __asm__("FUN_0844eab8");
int f08437a50() __asm__("FUN_08437a50");

int f08437a50()
{
    CHBTrace t(&tiW);
    t.info(m08437a50);
    int a = -1;
    int b = -1;
    int c = -1;
    int d = -1;
    int e = -1;
    int f = -1;
    int g = -1;
    int h = -1;
    rd(u0, w0, &a);
    rd(u0, w1, &b);
    rd(u0, w2, &c);
    rd(u0, w3, &d);
    rd(u0, w4, &e);
    rd(u0, w5, &f);
    rd(u0, w6, &g);
    rd(u0, w7, &h);
    void *p = getp(nmW);
    pe(p, a, c, b, d, (int)e, f, g, h);
    pc(p);
    return 0;
}
