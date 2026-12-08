/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10Rc0868d2f8C1EPKv=0x08609b84 */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08548a60 __asm__("d_09cdfe90");
void g08548a60(char *, int *) __asm__("FUN_0806dfe8");
extern char vt0854ec98[] __asm__("d_095591b4");
void g0854ec98(char *) __asm__("FUN_0807dd08");
int g08556340() __asm__("FUN_0855632c");
void f08548a60(char *s, int b) __asm__("FUN_08548a60");
void f08548a60(char *s, int b)
{
    int k = b;
    CHBTrace t(&ti08548a60);
    g08548a60(s + 0x1e8, &k);
}
struct Rc0868d2f8 { Rc0868d2f8(const void *); ~Rc0868d2f8(); int m_; };
Rc0868d2f8 f0868d2f8(char *s) __asm__("FUN_0868d2f8");
Rc0868d2f8 f0868d2f8(char *s) { return Rc0868d2f8(s + 0xd4); }
