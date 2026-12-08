/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08570370 __asm__("d_09ce0a2c");
extern const char s08570370[] __asm__("s_095646b8");
int g08570370(int, char *, int) __asm__("FUN_08175794");
void f08570370(char *self, int *a) __asm__("FUN_08570370");
void f08570370(char *self, int *a)
{
    CHBTrace t(&ti08570370);
    if (t.isEnabled(64))
        t.debug(s08570370, *a);
    char *p = self ? self + 0x76c : 0;
    g08570370(*(int *)(self + 0x914), p, *a);
}
extern const CHBTraceInfo ti085703e8 __asm__("d_09ce0a2c");
extern const char s085703e8[] __asm__("s_095646fc");
int g085703e8(int, char *, int) __asm__("FUN_08175830");
void f085703e8(char *self, int *a) __asm__("FUN_085703e8");
void f085703e8(char *self, int *a)
{
    CHBTrace t(&ti085703e8);
    if (t.isEnabled(64))
        t.debug(s085703e8, *a);
    char *p = self ? self + 0x76c : 0;
    g085703e8(*(int *)(self + 0x914), p, *a);
}
extern const CHBTraceInfo ti085704d0 __asm__("d_09ce0a2c");
extern const char s085704d0[] __asm__("s_09564774");
int g085704d0(int, char *, int) __asm__("FUN_081759d8");
void f085704d0(char *self, int *a) __asm__("FUN_085704d0");
void f085704d0(char *self, int *a)
{
    CHBTrace t(&ti085704d0);
    if (t.isEnabled(64))
        t.debug(s085704d0, *a);
    char *p = self ? self + 0x76c : 0;
    g085704d0(*(int *)(self + 0x914), p, *a);
}
extern const CHBTraceInfo ti08570548 __asm__("d_09ce0a2c");
extern const char s08570548[] __asm__("s_095647b4");
int g08570548(int, char *, int) __asm__("FUN_08175a74");
void f08570548(char *self, int *a) __asm__("FUN_08570548");
void f08570548(char *self, int *a)
{
    CHBTrace t(&ti08570548);
    if (t.isEnabled(64))
        t.debug(s08570548, *a);
    char *p = self ? self + 0x76c : 0;
    g08570548(*(int *)(self + 0x914), p, *a);
}
extern const CHBTraceInfo ti08570ca4 __asm__("d_09ce09e4");
extern const char s08570ca4[] __asm__("s_09564ae8");
int g08570ca4(int, char *, int) __asm__("FUN_081767c0");
void f08570ca4(char *self, int *a) __asm__("FUN_08570ca4");
void f08570ca4(char *self, int *a)
{
    CHBTrace t(&ti08570ca4);
    if (t.isEnabled(64))
        t.debug(s08570ca4, *a);
    char *p = self ? self + 0x76c : 0;
    g08570ca4(*(int *)(self + 0x914), p, *a);
}
