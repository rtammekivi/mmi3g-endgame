/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08830f38 __asm__("d_09cfd034");
extern const CHBTraceInfo trace08830cfc __asm__("d_09cfd0b8");
extern const char msg08830cfc[] __asm__("s_09660480");

struct Cnt1bc {
    int m_0;
    int count;
    char m_8[24];
    int m_20;
};

struct Chk80949b0 {
    int check(void *target) __asm__("FUN_080949b0");
};

class CBthsPhonebookObj;

class CBthsPhonebookObj {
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
    virtual void s35();
    virtual void s36();
    void f1() __asm__("FUN_08830f38");
    void f2(CBthsPhonebookObj *o) __asm__("FUN_08830cfc");
    void other(CBthsPhonebookObj *o) __asm__("FUN_086b1d80");

    char m_4[16];
    Chk80949b0 *m_14;
    char m_pad[0x1b0 - 24];
    int m_1b0[3];
    Cnt1bc m_1bc;
};

void CBthsPhonebookObj::f1()
{
    CHBTrace trace(&trace08830f38);
    m_1bc.count++;
    m_1bc.m_20 = 0;
    s30();
}

void CBthsPhonebookObj::f2(CBthsPhonebookObj *o)
{
    CHBTrace trace(&trace08830cfc);
    if (o->m_14->check(m_1b0)) {
        trace.error(msg08830cfc);
        s36();
    } else {
        other(o);
    }
}
