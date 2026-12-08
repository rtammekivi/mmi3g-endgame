/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti0856fa88 __asm__("d_09ce0900");
extern const char s0856fa88[] __asm__("s_09564154");
void g0856fa88(char *, int *) __asm__("FUN_0858bacc");
void f0856fa88(char *self, int *a) __asm__("FUN_0856fa88");
void f0856fa88(char *self, int *a)
{
    CHBTrace t(&ti0856fa88);
    if (t.isEnabled(64))
        t.debug(s0856fa88, *a);
    g0856fa88(self + 0x1340, a);
}
extern const CHBTraceInfo ti08571b20 __asm__("d_09ce0918");
extern const char s08571b20[] __asm__("s_09565048");
void g08571b20(char *, int *) __asm__("FUN_08591b48");
void f08571b20(char *self, int *a) __asm__("FUN_08571b20");
void f08571b20(char *self, int *a)
{
    CHBTrace t(&ti08571b20);
    if (t.isEnabled(64))
        t.debug(s08571b20, *a);
    g08571b20(self + 0xd88, a);
}
extern const CHBTraceInfo ti08570300 __asm__("d_09ce0a2c");
extern const char s08570300[] __asm__("s_0956467c");
int g08570300(int, char *) __asm__("FUN_081757e8");
void f08570300(char *self) __asm__("FUN_08570300");
void f08570300(char *self)
{
    CHBTrace t(&ti08570300);
    if (t.isEnabled(64))
        t.debug(s08570300);
    char *p = self ? self + 0x76c : 0;
    g08570300(*(int *)(self + 0x914), p);
}
extern const CHBTraceInfo ti08570460 __asm__("d_09ce0a2c");
extern const char s08570460[] __asm__("s_0956473c");
int g08570460(int, char *) __asm__("FUN_08175a2c");
void f08570460(char *self) __asm__("FUN_08570460");
void f08570460(char *self)
{
    CHBTrace t(&ti08570460);
    if (t.isEnabled(64))
        t.debug(s08570460);
    char *p = self ? self + 0x76c : 0;
    g08570460(*(int *)(self + 0x914), p);
}
