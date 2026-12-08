/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9R08675534C1EPKv=0x08609b84 _ZN9R08676808C1EPKv=0x08609b84 _ZN9R0867da28C1EPKv=0x08635498 _ZN9R0867da98C1EPKv=0x08635498 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct R08675534 {
    R08675534(const void *);
    ~R08675534();
    int m_;
};
extern const CHBTraceInfo ti08675534 __asm__("d_09ce4550");
extern const char info08675534[] __asm__("d_09ce3c30");
R08675534 f08675534(char *self) __asm__("FUN_08675534");
R08675534 f08675534(char *self)
{
    CHBTrace t(&ti08675534);
    G g(info08675534);
    return R08675534(self + 392);
}

struct R08676808 {
    R08676808(const void *);
    ~R08676808();
    int m_;
};
extern const CHBTraceInfo ti08676808 __asm__("d_09ce40d0");
extern const char info08676808[] __asm__("d_09ce3c30");
R08676808 f08676808(char *self) __asm__("FUN_08676808");
R08676808 f08676808(char *self)
{
    CHBTrace t(&ti08676808);
    G g(info08676808);
    return R08676808(self + 536);
}

struct R0867da28 {
    R0867da28(const void *);
    ~R0867da28();
    int m_;
};
extern const CHBTraceInfo ti0867da28 __asm__("d_09ce41f0");
extern const char info0867da28[] __asm__("d_09ce3c30");
R0867da28 f0867da28(char *self) __asm__("FUN_0867da28");
R0867da28 f0867da28(char *self)
{
    CHBTrace t(&ti0867da28);
    G g(info0867da28);
    return R0867da28(self + 456);
}

struct R0867da98 {
    R0867da98(const void *);
    ~R0867da98();
    int m_;
};
extern const CHBTraceInfo ti0867da98 __asm__("d_09ce4208");
extern const char info0867da98[] __asm__("d_09ce3c30");
R0867da98 f0867da98(char *self) __asm__("FUN_0867da98");
R0867da98 f0867da98(char *self)
{
    CHBTrace t(&ti0867da98);
    G g(info0867da98);
    return R0867da98(self + 428);
}
