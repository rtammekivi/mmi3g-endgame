/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti083e5a08 __asm__("d_09cdaaac");
extern const char m083e5a08[] __asm__("s_094fe1f4");
void g083e5a08(int o, const long long &v) __asm__("FUN_083e581c");
void f083e5a08(char *self, const long long &v) __asm__("FUN_083e5a08");
void f083e5a08(char *self, const long long &v)
{
    CHBTrace t(&ti083e5a08);
    t.info(m083e5a08, v);
    g083e5a08(*(int *)(self + 180), v);
}

extern const CHBTraceInfo ti083e5d88 __asm__("d_09cdaaac");
extern const char m083e5d88[] __asm__("s_094fe3d8");
void g083e5d88(int o, const long long &v) __asm__("FUN_083e5054");
void f083e5d88(char *self, const long long &v) __asm__("FUN_083e5d88");
void f083e5d88(char *self, const long long &v)
{
    CHBTrace t(&ti083e5d88);
    t.info(m083e5d88, v);
    g083e5d88(*(int *)(self + 180), v);
}
