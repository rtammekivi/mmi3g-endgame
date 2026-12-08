/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08569484 __asm__("d_09ce075c");
extern const char s08569484[] __asm__("s_0956186c");
char *g08569484(char *) __asm__("FUN_08569044");
void f08569484(char *self) __asm__("FUN_08569484");
void f08569484(char *self)
{
    CHBTrace t(&ti08569484);
    short v = *(short *)(g08569484(self + 0x98) + 24);
    t.info(s08569484, v);
    (*(void (**)(char *, unsigned short))(*(char **)self + 16))(self, v);
}
extern const CHBTraceInfo ti085694fc __asm__("d_09ce075c");
extern const char s085694fc[] __asm__("s_095618a0");
char *g085694fc(char *) __asm__("FUN_08569056");
void f085694fc(char *self) __asm__("FUN_085694fc");
void f085694fc(char *self)
{
    CHBTrace t(&ti085694fc);
    short v = *(short *)(g085694fc(self + 0x98) + 24);
    t.info(s085694fc, v);
    (*(void (**)(char *, unsigned short))(*(char **)self + 20))(self, v);
}
extern const CHBTraceInfo ti08569574 __asm__("d_09ce075c");
extern const char s08569574[] __asm__("s_095618d4");
char *g08569574(char *) __asm__("FUN_08569068");
void f08569574(char *self) __asm__("FUN_08569574");
void f08569574(char *self)
{
    CHBTrace t(&ti08569574);
    short v = *(short *)(g08569574(self + 0x98) + 24);
    t.info(s08569574, v);
    (*(void (**)(char *, unsigned short))(*(char **)self + 24))(self, v);
}
extern const CHBTraceInfo ti085695ec __asm__("d_09ce075c");
extern const char s085695ec[] __asm__("s_09561904");
char *g085695ec(char *) __asm__("FUN_0856907a");
void f085695ec(char *self) __asm__("FUN_085695ec");
void f085695ec(char *self)
{
    CHBTrace t(&ti085695ec);
    short v = *(short *)(g085695ec(self + 0x98) + 24);
    t.info(s085695ec, v);
    (*(void (**)(char *, unsigned short))(*(char **)self + 28))(self, v);
}
extern const CHBTraceInfo ti08569664 __asm__("d_09ce075c");
extern const char s08569664[] __asm__("s_09561934");
char *g08569664(char *) __asm__("FUN_0856908c");
void f08569664(char *self) __asm__("FUN_08569664");
void f08569664(char *self)
{
    CHBTrace t(&ti08569664);
    short v = *(short *)(g08569664(self + 0x98) + 24);
    t.info(s08569664, v);
    (*(void (**)(char *, unsigned short))(*(char **)self + 32))(self, v);
}
