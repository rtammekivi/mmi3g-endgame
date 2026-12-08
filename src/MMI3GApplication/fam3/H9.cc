/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN2R5C1Ei=0x08609e88 _ZN2R5D1Ev=0x08609ae0 _ZN2O5C1Ev=0x086e6200 _ZN2O5D1Ev=0x086e6554 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct R5 {
    R5(int);
    R5(const R5 &);
    ~R5();
    int m_[3];
};
struct O5 {
    O5();
    ~O5();
    char m_[200];
};
extern const char info[] __asm__("d_09ce3c30");

int s0865f740(char *, int *) __asm__("FUN_0865f2b8");
int *t0865f740(char *, int) __asm__("FUN_0865c7c8");
void f0865f740(char *self, int a, int *o1, int *o2) __asm__("FUN_0865f740");
void f0865f740(char *self, int a, int *o1, int *o2)
{
    G g(*(const void **)(self + 1616));
    int i = s0865f740(self + 320, &a);
    if (i != -1)
        *o1 = *t0865f740(self + 320, i);
    int j = s0865f740(self + 348, &a);
    if (j != -1)
        *o2 = *t0865f740(self + 348, j);
}

extern const CHBTraceInfo ti08674ce0 __asm__("d_09ce3ec0");
R5 mk08674ce0(char *) __asm__("FUN_08674864");
int s08674ce0(O5 *, R5 *, int) __asm__("FUN_086e732c");
int f08674ce0(char *self) __asm__("FUN_08674ce0");
int f08674ce0(char *self)
{
    CHBTrace t(&ti08674ce0);
    G g(info);
    O5 o;
    int r;
    {
        R5 tmp = mk08674ce0(self);
        r = s08674ce0(&o, &tmp, 0);
    }
    return r;
}
