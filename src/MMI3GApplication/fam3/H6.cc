/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN2O1C1Ev=0x086de010 _ZN2O1D1Ev=0x086de0a0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct O1 {
    O1();
    ~O1();
    int m_[2];
};
extern const char info[] __asm__("d_09ce3c30");

int s0867bc3c(O1 *, int, int, int, int) __asm__("FUN_086ded08");
int f0867bc3c(char *self, int a, int b) __asm__("FUN_0867bc3c");
int f0867bc3c(char *self, int a, int b)
{
    G g(info);
    O1 o;
    if (s0867bc3c(&o, 10, a, 60, b))
        return 0;
    return 1;
}

int f0867cf88(char *self, int k) __asm__("FUN_0867cf88");
int f0867cf88(char *self, int k)
{
    G g(info);
    if (k == 1)
        return *(int *)(self + 780);
    if (k == 2)
        return *(int *)(self + 784);
    if (k == 4)
        return *(int *)(self + 788);
    return 0;
}

struct V08675dcc {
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int vf(int, int);
};
extern const CHBTraceInfo ti08675dcc __asm__("d_09ce3e60");
void s08675dcc(int, int) __asm__("FUN_086e32d8");
void f08675dcc(V08675dcc *self, int a, int b) __asm__("FUN_08675dcc");
void f08675dcc(V08675dcc *self, int a, int b)
{
    CHBTrace t(&ti08675dcc);
    G g(info);
    s08675dcc(*(int *)((char *)self + 292), self->vf(a, b));
}

extern const CHBTraceInfo ti08675d28 __asm__("d_09ce3e6c");
void *opnew08675d28(unsigned) __asm__("FUN_0807e738");
void ctor08675d28(void *) __asm__("FUN_086e3288");
void s08675d28(int) __asm__("FUN_086e3260");
void f08675d28(char *self) __asm__("FUN_08675d28");
void f08675d28(char *self)
{
    CHBTrace t(&ti08675d28);
    G g(info);
    char *p = self + 252;
    if (!*(int *)(p + 40)) {
        void *o = opnew08675d28(12);
        if (o)
            ctor08675d28(o);
        *(void **)(p + 40) = o;
    }
    s08675d28(*(int *)(self + 292));
}

void s08663fd4(char *, int *, int) __asm__("FUN_086637f0");
void t08663fd4(char *, int *, int *) __asm__("FUN_08663be4");
void f08663fd4(char *self, int a, int b, int c, int d) __asm__("FUN_08663fd4");
void f08663fd4(char *self, int a, int b, int c, int d)
{
    G g(*(const void **)(self + 1616));
    s08663fd4(self + 648, &a, b);
    s08663fd4(self + 684, &a, c);
    t08663fd4(self + 720, &a, &d);
}
