/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti085ff3e4 __asm__("d_09ce2c98");
extern const char s085ff3e4[] __asm__("s_0959d840");
void f085ff3e4(char *self, int *a) __asm__("FUN_085ff3e4");
void f085ff3e4(char *self, int *a)
{
    CHBTrace t(&ti085ff3e4);
    t.info(s085ff3e4, *a);
    char *o = self + 20;
    (*(void (**)(char *, int *))(*(char **)o + 32))(o, a);
}
extern const CHBTraceInfo ti085ff528 __asm__("d_09ce2bc0");
extern const char s085ff528[] __asm__("s_0959d894");
void f085ff528(char *self, int *a) __asm__("FUN_085ff528");
void f085ff528(char *self, int *a)
{
    CHBTrace t(&ti085ff528);
    t.info(s085ff528, *a);
    char *o = self + 20;
    (*(void (**)(char *, int *))(*(char **)o + 56))(o, a);
}
extern const CHBTraceInfo ti085ff58c __asm__("d_09ce2c80");
extern const char s085ff58c[] __asm__("s_0959d8c0");
void f085ff58c(char *self, int *a) __asm__("FUN_085ff58c");
void f085ff58c(char *self, int *a)
{
    CHBTrace t(&ti085ff58c);
    t.info(s085ff58c, *a);
    char *o = self + 20;
    (*(void (**)(char *, int *))(*(char **)o + 60))(o, a);
}
extern const CHBTraceInfo ti08561590 __asm__("d_09ce05f0");
extern const char s08561590[] __asm__("s_0955e3c0");
void g08561590(char *, int) __asm__("FUN_08560808");
void f08561590(char *self, int *a) __asm__("FUN_08561590");
void f08561590(char *self, int *a)
{
    CHBTrace t(&ti08561590);
    t.info(s08561590, *a);
    g08561590(self + 0x290, *a);
}
extern const CHBTraceInfo ti08561654 __asm__("d_09ce05d8");
extern const char s08561654[] __asm__("s_0955e430");
void g08561654(char *, int) __asm__("FUN_08560874");
void f08561654(char *self, int *a) __asm__("FUN_08561654");
void f08561654(char *self, int *a)
{
    CHBTrace t(&ti08561654);
    t.info(s08561654, *a);
    g08561654(self + 0x290, *a);
}
extern const CHBTraceInfo ti085616b0 __asm__("d_09ce05cc");
extern const char s085616b0[] __asm__("s_0955e460");
void g085616b0(char *, int) __asm__("FUN_085608a8");
void f085616b0(char *self, int *a) __asm__("FUN_085616b0");
void f085616b0(char *self, int *a)
{
    CHBTrace t(&ti085616b0);
    t.info(s085616b0, *a);
    g085616b0(self + 0x290, *a);
}
