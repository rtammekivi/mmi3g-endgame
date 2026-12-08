/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern const CHBTraceInfo ti0867e384 __asm__("d_09ce43d0");
extern const char info0867e384[] __asm__("d_09ce3c30");
int a0867e384(int, unsigned char) __asm__("FUN_0860fea4");
void b0867e384(int, unsigned char, int) __asm__("FUN_0865b20c");
void f0867e384(char *self, int x) __asm__("FUN_0867e384");
void f0867e384(char *self, int x)
{
    CHBTrace t(&ti0867e384);
    G g(info0867e384);
    int v = a0867e384(*(int *)(self + 684), *(unsigned char *)(self + 388));
    b0867e384(v, *(unsigned char *)(self + 204), x);
}

extern const CHBTraceInfo ti0867e40c __asm__("d_09ce43dc");
extern const char info0867e40c[] __asm__("d_09ce3c30");
int a0867e40c(int, unsigned char) __asm__("FUN_0860fea4");
void b0867e40c(int, unsigned char, int) __asm__("FUN_0865b230");
void f0867e40c(char *self, int x) __asm__("FUN_0867e40c");
void f0867e40c(char *self, int x)
{
    CHBTrace t(&ti0867e40c);
    G g(info0867e40c);
    int v = a0867e40c(*(int *)(self + 684), *(unsigned char *)(self + 388));
    b0867e40c(v, *(unsigned char *)(self + 204), x);
}
