/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const char strTrue[] __asm__("s_0966051c");
extern const char strFalse[] __asm__("s_09660524");
extern const CHBTraceInfo trace08830fc0 __asm__("d_09cfd088");
extern const char msg08830fc0[] __asm__("s_0966052c");
extern const CHBTraceInfo trace08831048 __asm__("d_09cfd07c");
extern const char msg08831048[] __asm__("s_09660554");

struct Sub1b0 {
    void apply() __asm__("FUN_08094a38");
};

class CBthsPhonebookRes {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    
    virtual void s33();
    virtual void s34();
    virtual void s35(int a);
    virtual void s36();
    virtual void s37();
    void f1(int ok) __asm__("FUN_08830fc0");
    void f2(int ok) __asm__("FUN_08831048");

private:
    char m_4[0x1b0 - 4];
    Sub1b0 m_1b0;
    char m_1b1[0x22c - 0x1b1];
    int m_22c;
    int m_230;
    int m_234;
};

void CBthsPhonebookRes::f1(int ok)
{
    CHBTrace trace(&trace08830fc0);
    trace.info(msg08830fc0, ok ? strTrue : strFalse);
    m_234 = ok;
    m_22c = ok;
    if (!ok)
        s35(0);
    else
        m_1b0.apply();
}

void CBthsPhonebookRes::f2(int ok)
{
    CHBTrace trace(&trace08831048);
    trace.info(msg08831048, ok ? strTrue : strFalse);
    m_230 = ok;
    if (!ok) {
        s32();
        s37();
    } else {
        s36();
    }
}
