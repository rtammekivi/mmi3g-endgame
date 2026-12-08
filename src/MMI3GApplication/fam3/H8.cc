/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN2R4D1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct R4 {
    R4(const R4 &);
    ~R4();
    int m_[3];
};
void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
void del(void *) __asm__("FUN_0807e414");
extern const char info[] __asm__("d_09ce3c30");

extern const char str0867ce94[] __asm__("s_095b7760");
int f0867ce94(char *self, int k) __asm__("FUN_0867ce94");
int f0867ce94(char *self, int k)
{
    G g(info);
    if (k == 1)
        return *(int *)(self + 768);
    if (k == 2)
        return *(int *)(self + 772);
    if (k == 4)
        return *(int *)(self + 776);
    hbAssertFailed(8265, str0867ce94);
    return 0;
}

extern const CHBTraceInfo ti0867d6cc __asm__("d_09ce3d28");
void a0867d6cc(char *) __asm__("FUN_08687b50");
R4 mk0867d6cc(char *) __asm__("FUN_08674794");
int b0867d6cc(char *, R4 *, int) __asm__("FUN_0867d040");
void f0867d6cc(char *self) __asm__("FUN_0867d6cc");
void f0867d6cc(char *self)
{
    CHBTrace t(&ti0867d6cc);
    G g(info);
    a0867d6cc(self);
    int ok;
    {
        R4 r = mk0867d6cc(self);
        ok = b0867d6cc(self, &r, 1);
    }
    if (ok)
        self[1003] = 1;
}
