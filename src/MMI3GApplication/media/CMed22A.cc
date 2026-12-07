/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1TC1Ev=0x09182524 _ZN1TD1Ev=0x09182574 */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08784848 __asm__("d_09cf8764");
extern const char fmt08784848[] __asm__("s_095f06e0");

int name08784848(const long long *a) __asm__("FUN_0878bd78");

struct T {
    T();
    ~T();
    long long m_0;
    int m_8;
};

struct Sink08784848 {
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
    virtual void v14(T *t);
};

struct Cls08784848 {
    void f(const long long *a) __asm__("FUN_08784848");

    char m_pad0[8];
    Sink08784848 *m_8;
};

void Cls08784848::f(const long long *a)
{
    CHBTrace trace(&trace08784848);
    trace.info(fmt08784848, name08784848(a), *a);
    T t;
    t.m_0 = *a;
    t.m_8 = 0;
    m_8->v14(&t);
}
