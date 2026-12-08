/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN4R44kC1EiiiRK9CHBStringS2_ii=0x0863a360 _ZN4R44kD1Ev=0x0863a324 */
#include "CHBString.h"
extern const char s08612dbc[] __asm__("d_095a5a54");
struct P08612 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };
struct R44k { int a[11]; R44k(int, int, int, const CHBString &, const CHBString &, int, int); ~R44k(); P08612 *get() __asm__("FUN_08612d84"); };
void f08612dbc() __asm__("FUN_08612dbc");
void f08612dbc()
{
    R44k(4, 0, 0, CHBString(s08612dbc), CHBString(s08612dbc), 0, 0).get()->v3();
}
void f08612e48() __asm__("FUN_08612e48");
void f08612e48()
{
    R44k(2, 0, 0, CHBString(s08612dbc), CHBString(s08612dbc), 0, 0).get()->v3();
}
void f086139d8(int, int a) __asm__("FUN_086139d8");
void f086139d8(int, int a)
{
    R44k(5, 0, a, CHBString(s08612dbc), CHBString(s08612dbc), 0, 0).get()->v3();
}
void g0862bf24(char *) __asm__("FUN_0862dae0");
extern const char s0862bf24[] __asm__("d_095a9218");
void f0862bf24(char *self) __asm__("FUN_0862bf24");
void f0862bf24(char *self)
{
    g0862bf24(self + 0x1f0);
    R44k(2, 0, 0, CHBString(s0862bf24), CHBString(s0862bf24), 0, 0).get()->v3();
}
