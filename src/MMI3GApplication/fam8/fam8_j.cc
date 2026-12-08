/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN2RqC1ERK9CHBString=0x0862383c _ZN2RqD1Ev=0x08623850 */
#include "CHBString.h"
#include "CHBTrace.h"
struct Rq { int m; Rq(const CHBString &); ~Rq(); };
extern const char s08623944[] __asm__("s_095a8e4c");
void g108623944(char *, int) __asm__("FUN_08634368");
void g208623944(char *, int) __asm__("FUN_086a54e4");
void f08623944(char *self, int b) __asm__("FUN_08623944");
void f08623944(char *self, int b)
{
    Rq r((CHBString(s08623944)));
    g108623944(self + 20, b);
    g208623944(self + 0x34c, b);
}
extern const char s08625ff8[] __asm__("s_095a9418");
void g108625ff8(char *, int, int *) __asm__("FUN_0862d628");
void g208625ff8(char *, int, int) __asm__("FUN_08625ecc");
void f08625ff8(char *self, int a, int *c) __asm__("FUN_08625ff8");
void f08625ff8(char *self, int a, int *c)
{
    Rq r((CHBString(s08625ff8)));
    g108625ff8(self + 0x1f0, a, c);
    g208625ff8(self, a, *c);
}
extern const CHBTraceInfo ti086238a8 __asm__("d_09ce3318");
extern const char s086238a8[] __asm__("s_095a8e34");
void g086238a8(char *, int, int) __asm__("FUN_08634134");
void f086238a8(char *self, int b, int c) __asm__("FUN_086238a8");
void f086238a8(char *self, int b, int c)
{
    CHBTrace t(&ti086238a8);
    Rq r((CHBString(s086238a8)));
    g086238a8(self + 20, b, c);
}
