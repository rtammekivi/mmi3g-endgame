/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN2R1C1Ei=0x08609af8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct R1 {
    R1(int);
    ~R1();
    int m_[3];
};
extern const char info[] __asm__("d_09ce3c30");

int f08675e60() __asm__("FUN_08675e60");
int f08675e60()
{
    G g(info);
    return 255;
}

int s08674578(char *) __asm__("FUN_08689728");
void f08674578(char *self) __asm__("FUN_08674578");
void f08674578(char *self)
{
    G g(info);
    s08674578(self);
}

extern const CHBTraceInfo ti08674518 __asm__("d_09ce3fb0");
void f08674518() __asm__("FUN_08674518");
void f08674518()
{
    CHBTrace t(&ti08674518);
    G g(info);
}

extern const CHBTraceInfo ti08675cc4 __asm__("d_09ce3e78");
int f08675cc4() __asm__("FUN_08675cc4");
int f08675cc4()
{
    CHBTrace t(&ti08675cc4);
    G g(info);
    return 255;
}

struct O086750d8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual R1 vf();
};
R1 f086750d8(char *self) __asm__("FUN_086750d8");
R1 f086750d8(char *self)
{
    G g(info);
    return (*(O086750d8 **)(self + 308))->vf();
}

int *s0865ce18(char *, int) __asm__("FUN_0865c830");
int f0865ce18(char *self, int a) __asm__("FUN_0865ce18");
int f0865ce18(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    return *s0865ce18(self + 4, a);
}

int s08657dcc(int) __asm__("FUN_086df084");
R1 f08657dcc(char *self, char *a) __asm__("FUN_08657dcc");
R1 f08657dcc(char *self, char *a)
{
    G g(*(const void **)(self + 240));
    return R1(s08657dcc(*(int *)(a + 40)));
}
