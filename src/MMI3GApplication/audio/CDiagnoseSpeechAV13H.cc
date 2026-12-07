/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti0860a658 __asm__("d_09ce3138");
extern const char fmtA0860a658[] __asm__("s_095a5a0c");
extern const char fmtB0860a658[] __asm__("s_095a5a20");
extern const char fmtC0860a658[] __asm__("s_095a5a38");
void a08769cf8(char *p, unsigned a, int b) __asm__("FUN_08769cf8");
char *g08681224() __asm__("FUN_08681224");
char *h08677100(char *p) __asm__("FUN_08677100");
struct Vt0860a658 {
    void (*fn[16])(char *, int, int);
};
struct Ob0860a658 {
    Vt0860a658 *vt;
};
void f0860a658(char *self, int *a, int *st) __asm__("FUN_0860a658");

void f0860a658(char *self, int *a, int *st)
{
    CHBTrace trace(&ti0860a658);
    if (*st == 2) {
        if (*a)
            trace.info(fmtA0860a658);
        else
            trace.info(fmtB0860a658);
        a08769cf8(self + 0x3e0, 0xc0000008, 0);
        if (*a == 0) {
            trace.info(fmtC0860a658);
            Ob0860a658 *o = (Ob0860a658 *)h08677100(g08681224());
            o->vt->fn[15]((char *)o, 1, 1);
            *(int *)(self + 0x78c) = 1;
        }
    }
}
