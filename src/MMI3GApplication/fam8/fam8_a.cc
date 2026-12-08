/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2R4C1Eii=0x08084d62 _ZN2R0C1Ev=0x08436f6c */
#include "CHBTrace.h"
struct R4 { int a[4]; R4(int, int); };
struct R0 { int a[4]; R0(); };
extern const CHBTraceInfo ti085e0c6c __asm__("d_09ce1d70");
extern const char s085e0c6c[] __asm__("s_095934e8");
void g085e0c6c(int) __asm__("FUN_08c779f8");
void f085e0c6c(char *self) __asm__("FUN_085e0c6c");
void f085e0c6c(char *self)
{
    CHBTrace t(&ti085e0c6c);
    t.warning(s085e0c6c);
    g085e0c6c(*(int *)(self + 0x114));
}
extern const CHBTraceInfo ti085e3ce0 __asm__("d_09ce1ea0");
extern const char s085e3ce0[] __asm__("s_09594450");
void g085e3ce0(char *) __asm__("FUN_085e3c60");
void f085e3ce0(char *self) __asm__("FUN_085e3ce0");
void f085e3ce0(char *self)
{
    CHBTrace t(&ti085e3ce0);
    t.info(s085e3ce0);
    g085e3ce0(self);
}
extern const CHBTraceInfo ti085ff5f0 __asm__("d_09ce2c68");
extern const char s085ff5f0[] __asm__("s_0959d8f0");
void g085ff5f0(char *, int) __asm__("FUN_085fdd08");
void f085ff5f0(char *self) __asm__("FUN_085ff5f0");
void f085ff5f0(char *self)
{
    CHBTrace t(&ti085ff5f0);
    t.info(s085ff5f0);
    g085ff5f0(self, 2);
}
extern const CHBTraceInfo ti085ff64c __asm__("d_09ce2c5c");
extern const char s085ff64c[] __asm__("s_0959d918");
void g085ff64c(char *, int) __asm__("FUN_085fdd08");
void f085ff64c(char *self) __asm__("FUN_085ff64c");
void f085ff64c(char *self)
{
    CHBTrace t(&ti085ff64c);
    t.info(s085ff64c);
    *(int *)(self + 0x138) = 0;
    g085ff64c(self, 0);
}
extern const CHBTraceInfo ti085ff6b0 __asm__("d_09ce2c50");
extern const char s085ff6b0[] __asm__("s_0959d93c");
void g085ff6b0(char *, int) __asm__("FUN_085fdd08");
void f085ff6b0(char *self) __asm__("FUN_085ff6b0");
void f085ff6b0(char *self)
{
    CHBTrace t(&ti085ff6b0);
    t.info(s085ff6b0);
    *(int *)(self + 0x138) = 1;
    g085ff6b0(self, 1);
}
extern const CHBTraceInfo ti085eddf4 __asm__("d_09ce2508");
int * g085eddf4(char *, int) __asm__("FUN_085eddc0");
int f085eddf4(char *self, int *a) __asm__("FUN_085eddf4");
int f085eddf4(char *self, int *a)
{
    CHBTrace t(&ti085eddf4);
    return *g085eddf4(self + 4, *a);
}
extern const CHBTraceInfo ti085f088c __asm__("d_09ce27a8");
void g085f088c(char *, int) __asm__("FUN_083cc388");
void f085f088c(char *self, int *a) __asm__("FUN_085f088c");
void f085f088c(char *self, int *a)
{
    CHBTrace t(&ti085f088c);
    g085f088c(self + 0x110, *a);
}
extern const CHBTraceInfo ti085ac304 __asm__("d_09ce1600");
extern const char s085ac304[] __asm__("s_0957b134");
void f085ac304(char *self, int *a) __asm__("FUN_085ac304");
void f085ac304(char *self, int *a)
{
    CHBTrace t(&ti085ac304);
    t.info(s085ac304, *a + 17);
}
extern const CHBTraceInfo ti08589240 __asm__("d_09ce0e14");
extern const char s08589240[] __asm__("s_0956e8e4");
void f08589240(char *self, int b) __asm__("FUN_08589240");
void f08589240(char *self, int b)
{
    CHBTrace t(&ti08589240);
    if (t.isEnabled(64))
        t.debug(s08589240, b);
}
extern const CHBTraceInfo ti085abe50 __asm__("d_09ce15e8");
extern const char s085abe50[] __asm__("s_0957b04c");
void f085abe50(char *self, int b) __asm__("FUN_085abe50");
void f085abe50(char *self, int b)
{
    CHBTrace t(&ti085abe50);
    if (t.isEnabled(64))
        t.debug(s085abe50, b);
}
extern const CHBTraceInfo ti085e0714 __asm__("d_09ce1da0");
R4 f085e0714(void) __asm__("FUN_085e0714");
R4 f085e0714(void)
{
    CHBTrace t(&ti085e0714);
    return R4(1, 0);
}
extern const CHBTraceInfo ti085f1258 __asm__("d_09ce27cc");
R0 f085f1258(void) __asm__("FUN_085f1258");
R0 f085f1258(void)
{
    CHBTrace t(&ti085f1258);
    return R0();
}
extern char vt0857e730[] __asm__("d_09a31390");
void f0857e730(int *s) __asm__("FUN_0857e730");
void f0857e730(int *s)
{
    s[0] = (int)vt0857e730;
    s[1] = (int)vt0857e730;
    s[2] = (int)vt0857e730;
    s[3] = (int)vt0857e730;
    s[4] = (int)vt0857e730;
    s[5] = (int)vt0857e730;
    s[6] = 0;
}
extern char vt0857fac8[] __asm__("d_09a31390");
void f0857fac8(int *s) __asm__("FUN_0857fac8");
void f0857fac8(int *s)
{
    s[0] = (int)vt0857fac8;
    s[3] = (int)vt0857fac8;
}
extern char vt085e4fac[] __asm__("d_09a31390");
void f085e4fac(int *s) __asm__("FUN_085e4fac");
void f085e4fac(int *s)
{
    s[1] = (int)vt085e4fac;
    s[2] = (int)vt085e4fac;
}
extern char vt085fbf40[] __asm__("d_0959aab0");
void g1085fbf40(char *) __asm__("FUN_08708800");
void g2085fbf40(char *) __asm__("FUN_080753b4");
void f085fbf40(char *s) __asm__("FUN_085fbf40");
void f085fbf40(char *s)
{
    *(int *)s = (int)vt085fbf40;
    *(int *)(s + 20) = (int)vt085fbf40 + 20;
    g1085fbf40(s + 20);
    g2085fbf40(s);
}
void g1085746ac(char *) __asm__("FUN_0808588c");
void g2085746ac(char *) __asm__("FUN_0855e270");
void f085746ac(char *s) __asm__("FUN_085746ac");
void f085746ac(char *s)
{
    g1085746ac(s + 104);
    g2085746ac(s);
}
void g085984c0(char *) __asm__("FUN_08343ed8");
void f085984c0(int *s, int a) __asm__("FUN_085984c0");
void f085984c0(int *s, int a)
{
    g085984c0((char *)(s + 1));
    *s = a;
}
void g08558ed0(int *) __asm__("FUN_0805f2ec");
void f08558ed0(int *s, int a) __asm__("FUN_08558ed0");
void f08558ed0(int *s, int a)
{
    g08558ed0(s);
    s[4] = a;
}
void g085ad2a4(int *) __asm__("FUN_08099b5c");
void f085ad2a4(int *s, int a) __asm__("FUN_085ad2a4");
void f085ad2a4(int *s, int a)
{
    g085ad2a4(s);
    s[4] = a;
}
long long f085bd450(int *s) __asm__("FUN_085bd450");
long long f085bd450(int *s)
{
    return *(long long *)(s + 1);
}
void f085ccf24(int *s, int *d) __asm__("FUN_085ccf24");
void f085ccf24(int *s, int *d)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}
char * f08593674(char *s) __asm__("FUN_08593674");
char * f08593674(char *s)
{
    return s + 0xa80;
}
void g08570018(int *) __asm__("FUN_08570000");
void f08570018(int *s) __asm__("FUN_08570018");
void f08570018(int *s)
{
    s[0] = 0;
    s[1] = 0;
    s[2] = 0;
    g08570018(s + 3);
}
