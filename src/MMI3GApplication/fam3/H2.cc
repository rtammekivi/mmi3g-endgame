/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct R2 {
    R2(const R2 &);
    ~R2();
    int m_[3];
};
extern const char info[] __asm__("d_09ce3c30");

int k1(char *, int *) __asm__("FUN_08661234");

void s08662600(char *, int) __asm__("FUN_08662460");
void f08662600(char *self, int a) __asm__("FUN_08662600");
void f08662600(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 48;
    int i = k1(s, &a);
    if (i != -1)
        s08662600(s, i);
}

void s08663ec8(char *, int *, int *) __asm__("FUN_08663be4");
void f08663ec8(char *self, int a, int b) __asm__("FUN_08663ec8");
void f08663ec8(char *self, int a, int b)
{
    G g(*(const void **)(self + 1616));
    int bb = b;
    s08663ec8(self + 584, &a, &bb);
}

void s086688f0(char *, int *, short *) __asm__("FUN_0866888c");
void f086688f0(char *self, int a, short b) __asm__("FUN_086688f0");
void f086688f0(char *self, int a, short b)
{
    G g(*(const void **)(self + 1616));
    s086688f0(self + 1476, &a, &b);
}

char *s0866148c(char *, int) __asm__("FUN_0865c868");
unsigned char f0866148c(char *self, int a) __asm__("FUN_0866148c");
unsigned char f0866148c(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 4;
    return *(unsigned char *)(s0866148c(s, k1(s, &a)) + 12);
}

extern const CHBTraceInfo ti08675468 __asm__("d_09ce4574");
void f08675468(char *self, short v) __asm__("FUN_08675468");
void f08675468(char *self, short v)
{
    CHBTrace t(&ti08675468);
    G g(info);
    *(short *)(self + 390) = v;
}

struct O08677150 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int v9();
};
O08677150 *s08677150(char *) __asm__("FUN_08677100");
R2 mk(int, int) __asm__("FUN_08609c34");
R2 f08677150(char *self) __asm__("FUN_08677150");
R2 f08677150(char *self)
{
    G g(info);
    return mk(s08677150(self)->v9(), 2);
}
