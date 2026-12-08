/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CSPHPersistenceDataC1Ev=0x0835cd10 _ZN19CSPHPersistenceDataD1Ev=0x0835cd58 */
#include "CHBTrace.h"
#include "CSPHPersistenceClientBase.h"

struct H088fe174 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const long long *a);
    virtual void v6(const long long *a);
    virtual void v7(const long long *a);
};

H088fe174 *gA088fe174(char *) __asm__("FUN_088fddb4");
H088fe174 *gB088fe174(char *) __asm__("FUN_088fd4cc");
H088fe174 *gC088fe174(char *) __asm__("FUN_088fd3c4");
H088fe174 *gD088fe174(char *) __asm__("FUN_088fd474");
H088fe174 *gE088fe174(char *) __asm__("FUN_088fd36c");
H088fe174 *gF088fe174(char *) __asm__("FUN_088fd524");
H088fe174 *gG088fe174(char *) __asm__("FUN_088fd580");
H088fe174 *gH088fe174(char *) __asm__("FUN_088fd5dc");
H088fe174 *gI088fe174(char *) __asm__("FUN_088fd638");
H088fe174 *gJ088fe174(char *) __asm__("FUN_088fd954");

extern const CHBTraceInfo i088fe174 __asm__("d_09d03188");
extern const char mA088fe174[] __asm__("s_096b9a64");
extern const char mB088fe174[] __asm__("s_096b98e8");

void f088fe174(char *self, const long long *a) __asm__("FUN_088fe174");
void f088fe174(char *self, const long long *a)
{
    CHBTrace t(&i088fe174);
    t.info(mA088fe174, *a);
    long long k = *a;
    if (k == 34)
        gA088fe174(self)->v5(a);
    else if (int c0 = k == 1 || k == 16)
        gB088fe174(self)->v5(a);
    else if (int c1 = k == 3 || k == 18)
        gC088fe174(self)->v5(a);
    else if (int c2 = k == 2 || k == 17)
        gD088fe174(self)->v5(a);
    else if ((unsigned long long)(k - 32) <= 1)
        gE088fe174(self)->v5(a);
    else if ((unsigned long long)(k - 0x100000) <= 0xfffff)
        gF088fe174(self)->v6(a);
    else if ((unsigned long long)(k - 0x300000) <= 25)
        gG088fe174(self)->v6(a);
    else if ((unsigned long long)(k - 0x400000) <= 8)
        gH088fe174(self)->v6(a);
    else if ((unsigned long long)(k - 0x500000) <= 10)
        gI088fe174(self)->v6(a);
    else if ((unsigned long long)(k - 0x10000) <= 0xffff)
        gJ088fe174(self)->v7(a);
    else {
        CSPHPersistenceData x;
        t.warning(mB088fe174);
        char *p = *(char **)(self + 20);
        char *vt = *(char **)p;
        int l24 = 3;
        int l20 = 2;
        (*(void (**)(char *, int *, const long long *, CSPHPersistenceData *, int *))(vt + 64 + 36))(p, &l24, a, &x, &l20);
    }
}
