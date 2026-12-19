/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace34 __asm__("d_09d83534");
extern const char s8b70[] __asm__("s_099e8b70");
extern const char s8b9c[] __asm__("s_099e8b9c");
extern const char s8e54[] __asm__("s_099e8e54");
extern const char s8ed8[] __asm__("s_099e8ed8");
extern const char s8f4c[] __asm__("s_099e8f4c");
extern const char s8f98[] __asm__("s_099e8f98");
extern const CHBTraceInfo trace84 __asm__("d_09d83584");
extern const char sa03c[] __asm__("s_099ea03c");
extern const char sa0bc[] __asm__("s_099ea0bc");
extern const char sa100[] __asm__("s_099ea100");
extern const char sa144[] __asm__("s_099ea144");
int *open(void *self, const char *tag) __asm__("FUN_089eb664");
int useRec(void *self, int *h, int f) __asm__("FUN_089eb9f4");
int rel(int *x) __asm__("FUN_0804ad68");
int f0922cf34(void *self) __asm__("FUN_0922cf34");
int f0922cf34(void *self)
{
    int ok = 1;
    CHBTrace t(&trace34);
    int *h = open(self, s8b70);
    if (!h) {
        t.error(s8ed8);
        ok = 0;
    } else {
        if (!useRec(self, h, 0)) {
            t.error(s8f4c);
            ok = 0;
        }
        if (rel(h)) {
            t.error(s8f98);
            ok = 0;
        }
    }
    return ok;
}
int f0922cdac(void *self, int b) __asm__("FUN_0922cdac");
int f0922cdac(void *self, int b)
{
    int ok = 1;
    CHBString name;
    CHBTrace t(&trace34);
    name = CHBString(s8b9c);
    int *h = open(self, name.c_str());
    if (h) {
        if (!useRec(self, h, b))
            ok = 0;
        if (rel(h)) {
            t.error(s8e54);
            ok = 0;
        }
    }
    return ok;
}
void f0922fe70(void *self) __asm__("FUN_0922fe70");
void f0922fe70(void *self)
{
    CHBString name(sa03c);
    int *h = open(self, name.c_str());
    CHBTrace t(&trace84);
    if (h) {
        if (!useRec(self, h, 0))
            t.error(sa0bc);
        if (rel(h))
            t.error(sa100);
    } else {
        t.error(sa144);
    }
}
