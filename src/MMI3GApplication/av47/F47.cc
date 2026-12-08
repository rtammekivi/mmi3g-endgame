/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern const CHBTraceInfo ti08674f98 __asm__("d_09ce45e0");
extern const char info08674f98[] __asm__("d_09ce3c30");
void f08674f98(char *self, int v) __asm__("FUN_08674f98");
void f08674f98(char *self, int v)
{
    CHBTrace t(&ti08674f98);
    G g(info08674f98);
    *(int *)(self + 340) = v;
}

extern const CHBTraceInfo ti08676374 __asm__("d_09ce42b0");
extern const char info08676374[] __asm__("d_09ce3c30");
void f08676374(char *self, int v) __asm__("FUN_08676374");
void f08676374(char *self, int v)
{
    CHBTrace t(&ti08676374);
    G g(info08676374);
    *(int *)(self + 576) = v;
}

extern const CHBTraceInfo ti086764a8 __asm__("d_09ce4298");
extern const char info086764a8[] __asm__("d_09ce3c30");
void f086764a8(char *self, int v) __asm__("FUN_086764a8");
void f086764a8(char *self, int v)
{
    CHBTrace t(&ti086764a8);
    G g(info086764a8);
    *(int *)(self + 580) = v;
}

extern const CHBTraceInfo ti0867674c __asm__("d_09ce40dc");
extern const char info0867674c[] __asm__("d_09ce3c30");
void f0867674c(char *self, int v) __asm__("FUN_0867674c");
void f0867674c(char *self, int v)
{
    CHBTrace t(&ti0867674c);
    G g(info0867674c);
    *(int *)(self + 548) = v;
}

extern const CHBTraceInfo ti086768d4 __asm__("d_09ce404c");
extern const char info086768d4[] __asm__("d_09ce3c30");
void f086768d4(char *self, int v) __asm__("FUN_086768d4");
void f086768d4(char *self, int v)
{
    CHBTrace t(&ti086768d4);
    G g(info086768d4);
    *(int *)(self + 552) = v;
}

extern const CHBTraceInfo ti08676934 __asm__("d_09ce4040");
extern const char info08676934[] __asm__("d_09ce3c30");
void f08676934(char *self, int v) __asm__("FUN_08676934");
void f08676934(char *self, int v)
{
    CHBTrace t(&ti08676934);
    G g(info08676934);
    *(int *)(self + 556) = v;
}
