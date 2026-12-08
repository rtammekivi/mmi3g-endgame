/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern const CHBTraceInfo ti08665118 __asm__("d_09ce37a4");
extern const char s08665118[] __asm__("s_095b3494");
void c08665118(char *, const int &, const int &) __asm__("FUN_086650b4");
void f08665118(char *self, int a, int b) __asm__("FUN_08665118");
void f08665118(char *self, int a, int b)
{
    CHBTrace t(&ti08665118);
    G g(*(const void **)(self + 1616));
    t.info(s08665118, a, b);
    c08665118(self + 1560, a, b);
}

extern const CHBTraceInfo ti0866519c __asm__("d_09ce37b0");
extern const char s0866519c[] __asm__("s_095b34cc");
void c0866519c(char *, const int &, const int &) __asm__("FUN_086650b4");
void f0866519c(char *self, int a, int b) __asm__("FUN_0866519c");
void f0866519c(char *self, int a, int b)
{
    CHBTrace t(&ti0866519c);
    G g(*(const void **)(self + 1616));
    t.info(s0866519c, a, b);
    c0866519c(self + 1532, a, b);
}

extern const CHBTraceInfo ti086652e0 __asm__("d_09ce3780");
extern const char s086652e0[] __asm__("s_095b356c");
void c086652e0(char *, const int &, const int &) __asm__("FUN_086650b4");
void f086652e0(char *self, int a, int b) __asm__("FUN_086652e0");
void f086652e0(char *self, int a, int b)
{
    CHBTrace t(&ti086652e0);
    G g(*(const void **)(self + 1616));
    t.info(s086652e0, a, b);
    c086652e0(self + 1504, a, b);
}
