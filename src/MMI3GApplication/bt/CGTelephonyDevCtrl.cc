/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileTelephonyDevCtrl[] __asm__("s_0950be14");

extern const CHBTraceInfo traceTelephonyDevCtrl __asm__("d_09cdb510");
extern const char msgDialNumber[] __asm__("s_0950bfcc");
extern const char msgDialNumberInvalid[] __asm__("s_0950bfdc");
extern const char msgDialNumberWithName[] __asm__("s_0950bff8");
extern const char msgDialNumberWithNameInvalid[] __asm__("s_0950c018");
extern const char msgDialAbort[] __asm__("s_0950c03c");
extern const char msgDialAbortInvalid[] __asm__("s_0950c064");

class CTelephonyImpl {
public:
    void dialNumber(const CHBString &number) __asm__("FUN_0841f4c8");
    void dialNumberWithName(const CHBString &number, const CHBString &name, const int &mode) __asm__("FUN_0841c6bc");
    void dialAbort() __asm__("FUN_0841a438");
    void setName(const CHBString &name) __asm__("FUN_08421bd0");
    void act1() __asm__("FUN_0841f8e0");
    void act2() __asm__("FUN_0841f0b8");
    void act3() __asm__("FUN_0841ef38");
    void act4() __asm__("FUN_0841eb20");
    void act5() __asm__("FUN_0841af40");
    void act6() __asm__("FUN_0841e858");
    void act7() __asm__("FUN_0841e590");
    void act8() __asm__("FUN_0841e2c8");
    void act9() __asm__("FUN_0841e000");
    void act10() __asm__("FUN_0841dd30");
    void act11() __asm__("FUN_0841da60");
    void act12() __asm__("FUN_0841be90");
    void act13() __asm__("FUN_0841ba7c");
    void act14() __asm__("FUN_0841b64c");
    void act15() __asm__("FUN_0841a700");
    void act16() __asm__("FUN_0842086c");
    void act17() __asm__("FUN_0841f648");
    void act18() __asm__("FUN_0841f230");
    void act19() __asm__("FUN_0841edec");
    void act20() __asm__("FUN_0841eca0");
    void act21() __asm__("FUN_0841da60");
    void actA(const int &a) __asm__("FUN_0841fd34");
    void actB(const int &a) __asm__("FUN_0841fbbc");
    void actC(const int &a) __asm__("FUN_084206f0");
    void actD(const int &a) __asm__("FUN_0841d280");
    void actE(const int &a, int b, int c, int d, int e) __asm__("FUN_0841b354");
    void actF(const int &a, int b, int c, int d) __asm__("FUN_0841ac50");
};

class CTelephonyListener {
public:
    void notify(int code) __asm__("FUN_0846c660");
};

class CGTelephonyDevCtrl {
public:
    void request1() __asm__("FUN_084189a0");
    void request2() __asm__("FUN_08418cf0");
    void request3() __asm__("FUN_08418d50");
    void request4() __asm__("FUN_08418e38");
    void request5() __asm__("FUN_08418e98");
    void request6() __asm__("FUN_08418f6c");
    void request7() __asm__("FUN_08418fcc");
    void request8() __asm__("FUN_0841902c");
    void request9() __asm__("FUN_0841908c");
    void request10() __asm__("FUN_084190ec");
    void request11() __asm__("FUN_0841914c");
    void request12() __asm__("FUN_084191f0");
    void request13() __asm__("FUN_08419250");
    void request14() __asm__("FUN_0841937c");
    void request15() __asm__("FUN_084193dc");
    void request16() __asm__("FUN_08418a44");
    void request17() __asm__("FUN_08418a00");
    void request18() __asm__("FUN_08418cac");
    void request19() __asm__("FUN_08418db0");
    void request20() __asm__("FUN_08418df4");
    void request21() __asm__("FUN_084191ac");

    void requestDialNumber(const CHBString &number) __asm__("FUN_08418aa4");
    void requestDialNumberWithName(const CHBString &number, const CHBString &name, const int &mode) __asm__("FUN_08418b54");
    void requestDialAbort() __asm__("FUN_08418c20");
    void requestSetName(const CHBString &name) __asm__("FUN_084186b8");
    void requestK(const unsigned char &a) __asm__("FUN_084188f0");
    void helperK(unsigned char a) __asm__("FUN_0841874c");
    void requestG(const int &a) __asm__("FUN_0841892c");
    void requestH(const int &a) __asm__("FUN_08418ef8");
    void requestI(const int &a, int b, int c, int d, int e) __asm__("FUN_084192b0");
    void requestJ(const int &a, int b, int c, int d) __asm__("FUN_08419318");

private:
    char m_0[20];
    CTelephonyListener m_listener;
    char m_21[0x2bc - 21];
    char m_2bc[52];
    CTelephonyImpl *m_impl;
    char m_2f4[4];
    CHBString m_name;
};

void CGTelephonyDevCtrl::request1()
{
    if (m_impl == 0) {
        hbAssertFailed(213, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x1 | 0x80000000);
    } else {
        m_impl->act1();
    }
}

void CGTelephonyDevCtrl::request2()
{
    if (m_impl == 0) {
        hbAssertFailed(304, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x2 | 0x80000000);
    } else {
        m_impl->act2();
    }
}

void CGTelephonyDevCtrl::request3()
{
    if (m_impl == 0) {
        hbAssertFailed(316, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x2 | 0x80000000);
    } else {
        m_impl->act3();
    }
}

void CGTelephonyDevCtrl::request4()
{
    if (m_impl == 0) {
        hbAssertFailed(344, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x8 | 0x80000000);
    } else {
        m_impl->act4();
    }
}

void CGTelephonyDevCtrl::request5()
{
    if (m_impl == 0) {
        hbAssertFailed(356, sourceFileTelephonyDevCtrl);
        m_listener.notify(0xf | 0x80000000);
    } else {
        m_impl->act5();
    }
}

void CGTelephonyDevCtrl::request6()
{
    if (m_impl == 0) {
        hbAssertFailed(388, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x9 | 0x80000000);
    } else {
        m_impl->act6();
    }
}

void CGTelephonyDevCtrl::request7()
{
    if (m_impl == 0) {
        hbAssertFailed(400, sourceFileTelephonyDevCtrl);
        m_listener.notify(0xa | 0x80000000);
    } else {
        m_impl->act7();
    }
}

void CGTelephonyDevCtrl::request8()
{
    if (m_impl == 0) {
        hbAssertFailed(412, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x6 | 0x80000000);
    } else {
        m_impl->act8();
    }
}

void CGTelephonyDevCtrl::request9()
{
    if (m_impl == 0) {
        hbAssertFailed(424, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x5 | 0x80000000);
    } else {
        m_impl->act9();
    }
}

void CGTelephonyDevCtrl::request10()
{
    if (m_impl == 0) {
        hbAssertFailed(436, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x4 | 0x80000000);
    } else {
        m_impl->act10();
    }
}

void CGTelephonyDevCtrl::request11()
{
    if (m_impl == 0) {
        hbAssertFailed(448, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x3 | 0x80000000);
    } else {
        m_impl->act11();
    }
}

void CGTelephonyDevCtrl::request12()
{
    if (m_impl == 0) {
        hbAssertFailed(472, sourceFileTelephonyDevCtrl);
        m_listener.notify(0xb | 0x80000000);
    } else {
        m_impl->act12();
    }
}

void CGTelephonyDevCtrl::request13()
{
    if (m_impl == 0) {
        hbAssertFailed(484, sourceFileTelephonyDevCtrl);
        m_listener.notify(0xc | 0x80000000);
    } else {
        m_impl->act13();
    }
}

void CGTelephonyDevCtrl::request14()
{
    if (m_impl == 0) {
        hbAssertFailed(520, sourceFileTelephonyDevCtrl);
        m_listener.notify(0xd | 0x80000000);
    } else {
        m_impl->act14();
    }
}

void CGTelephonyDevCtrl::request15()
{
    if (m_impl == 0) {
        hbAssertFailed(532, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x11 | 0x80000000);
    } else {
        m_impl->act15();
    }
}

void CGTelephonyDevCtrl::request16()
{
    if (m_impl == 0) {
        hbAssertFailed(233, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x2 | 0x80000000);
    } else {
        m_impl->act16();
    }
}

void CGTelephonyDevCtrl::request17()
{
    if (m_impl == 0)
        hbAssertFailed(225, sourceFileTelephonyDevCtrl);
    else
        m_impl->act17();
}

void CGTelephonyDevCtrl::request18()
{
    if (m_impl == 0)
        hbAssertFailed(296, sourceFileTelephonyDevCtrl);
    else
        m_impl->act18();
}

void CGTelephonyDevCtrl::request19()
{
    if (m_impl == 0)
        hbAssertFailed(328, sourceFileTelephonyDevCtrl);
    else
        m_impl->act19();
}

void CGTelephonyDevCtrl::request20()
{
    if (m_impl == 0)
        hbAssertFailed(336, sourceFileTelephonyDevCtrl);
    else
        m_impl->act20();
}

void CGTelephonyDevCtrl::request21()
{
    if (m_impl == 0)
        hbAssertFailed(460, sourceFileTelephonyDevCtrl);
    else
        m_impl->act21();
}

void CGTelephonyDevCtrl::requestSetName(const CHBString &name)
{
    m_name = name;
    if (m_impl)
        m_impl->setName(name);
}

void CGTelephonyDevCtrl::requestDialNumber(const CHBString &number)
{
    CHBTrace trace(&traceTelephonyDevCtrl);
    if (m_impl) {
        trace.info(msgDialNumber, number.c_str());
        m_impl->dialNumber(number);
    } else {
        hbAssertFailed(0xf7, sourceFileTelephonyDevCtrl);
        trace.warning(msgDialNumberInvalid);
        m_listener.notify(0x80000002);
    }
}

void CGTelephonyDevCtrl::requestDialNumberWithName(const CHBString &number, const CHBString &name, const int &mode)
{
    CHBTrace trace(&traceTelephonyDevCtrl);
    if (m_impl) {
        trace.info(msgDialNumberWithName, number.c_str(), name.c_str(), mode);
        m_impl->dialNumberWithName(number, name, mode);
    } else {
        hbAssertFailed(0x107, sourceFileTelephonyDevCtrl);
        trace.warning(msgDialNumberWithNameInvalid);
        m_listener.notify(0x80000002);
    }
}

void CGTelephonyDevCtrl::requestDialAbort()
{
    CHBTrace trace(&traceTelephonyDevCtrl);
    if (m_impl) {
        trace.info(msgDialAbort);
        m_impl->dialAbort();
    } else {
        hbAssertFailed(0x118, sourceFileTelephonyDevCtrl);
        trace.warning(msgDialAbortInvalid);
    }
}

void CGTelephonyDevCtrl::requestG(const int &a)
{
    if (m_impl == 0) {
        hbAssertFailed(194, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x80000000);
    } else if (a == 1) {
        m_impl->actA(a);
    } else {
        m_impl->actB(a);
    }
}

void CGTelephonyDevCtrl::requestH(const int &a)
{
    if (m_impl == 0) {
        hbAssertFailed(369, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x80000007);
    } else if (a == 4) {
        m_impl->actC(a);
    } else {
        m_impl->actD(a);
    }
}

void CGTelephonyDevCtrl::requestI(const int &a, int b, int c, int d, int e)
{
    if (m_impl == 0) {
        hbAssertFailed(496, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x8000000e);
    } else {
        m_impl->actE(a, b, c, d, e);
    }
}

void CGTelephonyDevCtrl::requestJ(const int &a, int b, int c, int d)
{
    if (m_impl == 0) {
        hbAssertFailed(508, sourceFileTelephonyDevCtrl);
        m_listener.notify(0x80000010);
    } else {
        m_impl->actF(a, b, c, d);
    }
}

typedef void (*TelListenerFn)(char *l, int a);

void CGTelephonyDevCtrl::requestK(const unsigned char &a)
{
    helperK(a);
    char *l = (char *)this + 20;
    (*(TelListenerFn *)(*(char **)l + 64 + 56))(l, 0);
}
