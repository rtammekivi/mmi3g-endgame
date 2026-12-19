/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08f76a80 __asm__("d_09d76ad0");
extern const char m108f76a80[] __asm__("s_099349c4");
void f08f76a80(char *self) __asm__("FUN_08f76a80");
void f08f76a80(char *self)
{
    CHBTrace t(&ti08f76a80);
    t.info(m108f76a80);
    char *p = self + 4;
    ((void (*)(char *, char *))*(void **)(*(char **)p + 32))(p, self + 136);
}

extern const CHBTraceInfo ti08f76ae0 __asm__("d_09d76ad0");
extern const char m108f76ae0[] __asm__("s_099349e4");
void f08f76ae0(char *self) __asm__("FUN_08f76ae0");
void f08f76ae0(char *self)
{
    CHBTrace t(&ti08f76ae0);
    t.info(m108f76ae0);
    char *p = self + 4;
    ((void (*)(char *, char *))*(void **)(*(char **)p + 36))(p, self + 136);
}
