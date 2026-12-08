/* cflags: -gcc=3.4 -fno-optimize-sibling-calls -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

inline void *operator new(unsigned, void *p) { return p; }

extern char vA[] __asm__("d_0952b8d0");
extern const char nm[] __asm__("s_0952b97c");

extern "C" {
void F75388(int) __asm__("FUN_08075388");
void F84cacd8(int) __asm__("FUN_084cacd8");
void F849ebb8(int, int, const CHBString *, int) __asm__("FUN_0849ebb8");
void F8f7baec(int *) __asm__("FUN_08f7baec");
void F8f7bb16(int *) __asm__("FUN_08f7bb16");
void F84cb2b4(int, int *) __asm__("FUN_084cb2b4");
}

void FUN_0849e300(int a, int b, const CHBString &c) __asm__("FUN_0849e300");
void FUN_0849e300(int a, int b, const CHBString &c)
{
    F75388(a);
    int cb = a + 20;
    F84cacd8(cb);
    int sub = a + 0x8c;
    {
        CHBString t(nm);
        F849ebb8(sub, b, &t, 0);
    }
    *(char **)a = vA;
    *(char **)cb = vA + 48;
    *(char **)sub = vA + 120;
    new ((void *)(a + 0x128)) CHBString(c);
    int L[2];
    int *Lp = L;
    F8f7baec(Lp);
    L[0] = 0;
    L[1] = 1;
    F84cb2b4(cb, Lp);
    F8f7bb16(Lp);
}
