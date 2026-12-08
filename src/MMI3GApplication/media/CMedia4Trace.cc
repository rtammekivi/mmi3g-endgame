/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace087cdcd8 __asm__("d_09cfa33c");
extern const char msg087cdcd8a[] __asm__("s_09625fa8");
extern const char msg087cdcd8b[] __asm__("s_09625fcc");
extern const CHBTraceInfo trace087cd0fc __asm__("d_09cfa408");
extern const char msg087cd0fca[] __asm__("s_09625a14");
extern const char msg087cd0fcb[] __asm__("s_09625a40");
extern const CHBTraceInfo trace087a56cc __asm__("d_09cf97f8");
extern const char msg087a56cca[] __asm__("s_09603dc4");
extern const char msg087a56ccb[] __asm__("s_09603dd4");
extern const char msg087a56ccc[] __asm__("s_09603de4");

struct T087cdcd8 {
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
    void f087cdcd8(int a, int *b) __asm__("FUN_087cdcd8");
    void f087cd0fc(int a, int *b) __asm__("FUN_087cd0fc");
    int m_4[3];
    int m_16;
    long long m_20;
    int m_28;
};

void T087cdcd8::f087cdcd8(int a, int *b)
{
    CHBTrace trace(&trace087cdcd8);
    if (a == m_16) {
        if (*b == 0) {
            trace.info(msg087cdcd8a, *b);
            vf20(1);
        } else {
            trace.error(msg087cdcd8b, *b);
            vf20(2);
        }
        m_16 = 0;
    }
}

void T087cdcd8::f087cd0fc(int a, int *b)
{
    CHBTrace trace(&trace087cd0fc);
    if ((m_16 == a) & (a != 0)) {
        if (*b == 0) {
            trace.info(msg087cd0fca, m_28, m_20);
            vf20(1);
        } else {
            trace.error(msg087cd0fcb, *b);
            vf20(2);
        }
    }
}

void f087a56cc(int a, int b, int c) __asm__("FUN_087a56cc");

void f087a56cc(int a, int b, int c)
{
    CHBTrace trace(&trace087a56cc);
    switch (c) {
    case 1:
        trace.info(msg087a56cca);
        break;
    case 2:
        trace.info(msg087a56ccb);
        break;
    case 3:
        trace.info(msg087a56ccc);
        break;
    }
}
