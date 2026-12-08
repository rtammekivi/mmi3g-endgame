/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN2R3C1Ei=0x08609b84 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct R3 {
    R3(int);
    ~R3();
    int m_[3];
};
extern const char info[] __asm__("d_09ce3c30");

char *s0865cb88(char *, int) __asm__("FUN_0865c868");
unsigned char f0865cb88(char *self, int a) __asm__("FUN_0865cb88");
unsigned char f0865cb88(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    return *(unsigned char *)(s0865cb88(self + 4, a) + 12);
}

int s0865cbd8(char *, int) __asm__("FUN_0865c868");
R3 f0865cbd8(char *self, int a) __asm__("FUN_0865cbd8");
R3 f0865cbd8(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    return R3(s0865cbd8(self + 4, a));
}

int a086603a8(char *, int *) __asm__("FUN_08660364");
unsigned short *b086603a8(char *, int) __asm__("FUN_0865d0fc");
unsigned short f086603a8(char *self, int a) __asm__("FUN_086603a8");
unsigned short f086603a8(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 1476;
    return *b086603a8(s, a086603a8(s, &a));
}

extern const CHBTraceInfo ti08675ea0 __asm__("d_09ce3e54");
int s08675ea0(int) __asm__("FUN_086e3330");
int f08675ea0(char *self) __asm__("FUN_08675ea0");
int f08675ea0(char *self)
{
    CHBTrace t(&ti08675ea0);
    G g(info);
    return s08675ea0(*(int *)(self + 292));
}

int a086614e4(char *, int *) __asm__("FUN_08661234");
int b086614e4(char *, int) __asm__("FUN_0865c868");
R3 f086614e4(char *self, int a) __asm__("FUN_086614e4");
R3 f086614e4(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 4;
    return R3(b086614e4(s, a086614e4(s, &a)));
}

int a08661998(char *, int *) __asm__("FUN_08661954");
int *b08661998(char *, int) __asm__("FUN_0865d6bc");
int f08661998(char *self, int a) __asm__("FUN_08661998");
int f08661998(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 92;
    int i = a08661998(s, &a);
    if (i != -1)
        return *b08661998(s, i);
    return 0;
}
