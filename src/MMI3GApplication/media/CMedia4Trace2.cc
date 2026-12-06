/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace087cdb9c __asm__("d_09cfa354");
extern const char msg087cdb9cA[] __asm__("s_09625f2c");
extern const char msg087cdb9cB[] __asm__("s_09625f34");
extern const char msg087cdb9cC[] __asm__("s_09625f3c");
extern const char msg087cdb9cD[] __asm__("s_09625f60");
extern const char msg087cdb9cE[] __asm__("s_09625f68");
extern const char msg087cdb9cF[] __asm__("s_09625f70");
extern const CHBTraceInfo trace087cf068 __asm__("d_09cfa3c0");
extern const char msg087cf068[] __asm__("s_096267c4");
extern const CHBTraceInfo trace087ac810 __asm__("d_09cf9900");
extern const char msg087ac810A[] __asm__("s_09607a9c");
extern const char msg087ac810B[] __asm__("s_09607ad8");
extern const char msg087ac810C[] __asm__("s_09607b14");

struct T087cdb9c {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20(int a);
    void f087cdb9c(int a, int *b) __asm__("FUN_087cdb9c");
    int m_4[3];
    int m_16;
    int m_20;
};

void T087cdb9c::f087cdb9c(int a, int *b)
{
    CHBTrace trace(&trace087cdb9c);
    if (a == m_16) {
        int err = *b;
        int ok = err == 0;
        if (ok) {
            trace.info(msg087cdb9cC, m_20 ? msg087cdb9cA : msg087cdb9cB, err);
            vf20(1);
        } else {
            trace.error(msg087cdb9cF, m_20 ? msg087cdb9cD : msg087cdb9cE, err);
            vf20(2);
        }
    }
}

struct S087cf068 {
    char m_pad[28];
    int m_28;
};

struct T087cf068 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20(int a);
    void g087ce24c(int c) __asm__("FUN_087ce24c");
    void g087cecd8(int c) __asm__("FUN_087cecd8");
    void f087cf068(int *a, int c) __asm__("FUN_087cf068");
    int m_4[5];
    long long m_24;
    char m_pad[32];
    int m_64;
};

void T087cf068::f087cf068(int *a, int c)
{
    CHBTrace trace(&trace087cf068);
    int err = *a;
    int ok = err == 0;
    if (ok) {
        S087cf068 *s = (S087cf068 *)((char *)this + 64);
        if (s->m_28 == 1)
            g087cecd8(c);
        else
            g087ce24c(c);
    } else {
        S087cf068 *s = (S087cf068 *)((char *)this + 64);
        trace.error(msg087cf068, s->m_28, err, m_24);
        vf20(2);
    }
}
