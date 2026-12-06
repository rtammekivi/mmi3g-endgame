/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CBTStrings3C1Ev=0x08fafe5c _ZN11CBTStrings3D1Ev=0x08fafebc _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CBTPasskeyStatusC1Ev=0x08faff34 _ZN16CBTPasskeyStatusD1Ev=0x08faff60 */
#include "CHBTrace.h"
#include "CBluetoothPresCtrl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const CHBTraceInfo traceDevCtrl __asm__("d_09d76b84");
extern const char msgDevCtrlSet[] __asm__("s_09938f44");
extern const char sourceFileDevCtrl[] __asm__("s_09938eb0");
extern const char msgDevCtrlOff[] __asm__("s_09938ec8");
extern const char msgDevCtrlOn[] __asm__("s_09938ef0");
extern const char msgDevCtrlSame[] __asm__("s_09938f14");

struct CGBluetoothDevValue {
    int value;
};

class CGBluetoothDevListener {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void onChange(int value);
    void notify(int value) __asm__("FUN_08f82aa0");
};

struct CBTStrings3 {
    CBTStrings3();
    ~CBTStrings3();
    CHBString m_a;
    CHBString m_b;
    CHBString m_c;
};

class CGBluetoothDevProxy {
public:
    void notifyState(unsigned code) __asm__("FUN_08fb0a70");
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(const int &);
    virtual void s5();
    virtual void s6(const int &);
    virtual void s7();
    virtual void s8();
    virtual void s9(const int &);
    virtual void s10(const int &);
    virtual void s11();
    virtual void s12(int);
    virtual void s13(const int &);
    virtual void s14(const CBTStrings3 &);
    virtual void s15();
    virtual void s16(const CBTPasskeyStatus &);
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
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43(const int &, const int &);
    virtual void s44(const int &);
    virtual void s45(const int &, const int &);
    virtual void s46(const int &);
    virtual void s47(const int &);
    virtual void s48(const int &);
    virtual void s49(const int &);
    virtual void s50(const int &);
    virtual void s51(const short &);
    virtual void s52(const int &);
    virtual void s53();
    virtual void s54(int, const int &);
    virtual void s55(int, const short &, const int &);
    virtual void s56(const int &);
    virtual void s57(const int &, const int &);
    virtual void s58(const int &);
    virtual void s59(const int &);
    virtual void s60(int);
    virtual void s61();
    virtual void s62();
    virtual void s63();
};

class CGBluetoothDevCtrl {
public:
    virtual ~CGBluetoothDevCtrl();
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
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    void fwdStrings(const CHBString &a, const CHBString &b, const CHBString &c) __asm__("FUN_08f861c8");
    void fwdTrace(int a) __asm__("FUN_08f86050");
    void fwdPasskey(const CBTDevice &device, int required, const CHBString &name) __asm__("FUN_08f85d40");
    void fwdNop() __asm__("FUN_08f85d20");
    void fwdChange(int a) __asm__("FUN_08f85aa8");
    void fwdState(int a) __asm__("FUN_08f859ac");
    void fwd1(int a, int b) __asm__("FUN_08f85a70");
    void fwd2() __asm__("FUN_08f85b70");
    void fwd3() __asm__("FUN_08f85b98");
    void fwd4() __asm__("FUN_08f85bc0");
    void fwd5(int a) __asm__("FUN_08f85be8");
    void fwd6(int a) __asm__("FUN_08f85c18");
    void fwd7(int a) __asm__("FUN_08f85c48");
    void fwd8(int a) __asm__("FUN_08f85c78");
    void fwd9(int a, int b) __asm__("FUN_08f85ca8");
    void fwd10(int a, int b) __asm__("FUN_08f85cec");
    void fwd12(int a, int b) __asm__("FUN_08f85e18");
    void fwd13(int a) __asm__("FUN_08f85f18");
    void fwd14(int a) __asm__("FUN_08f85f48");
    void fwd15(int a) __asm__("FUN_08f85f7c");
    void fwd16(int a, int b) __asm__("FUN_08f85fb0");
    void fwd17(int a) __asm__("FUN_08f85fe8");
    void fwd18(int a) __asm__("FUN_08f8601c");
    void fwd19(int a, short b, int c) __asm__("FUN_08f860c0");
    void fwd20(int a) __asm__("FUN_08f860f8");
    void fwd21(int a) __asm__("FUN_08f8612c");
    void fwd22(int a) __asm__("FUN_08f86160");
    void fwd23(int a) __asm__("FUN_08f86194");
    void fwd24(int a) __asm__("FUN_08f86244");
    void fwd11(short a) __asm__("FUN_08f85ddc");

private:
    int m_4[4];
    CGBluetoothDevProxy *proxy() { return (CGBluetoothDevProxy *)((char *)this + 20); }
    char m_pad[0x164 - 20];
    CGBluetoothDevListener *m_164;
    char m_168[4];
    int m_16c;
    int m_170;
    int m_174;
    int m_178;
    CGBluetoothDevValue m_17c;
};

void CGBluetoothDevCtrl::fwd1(int a, int b)
{
    CGBluetoothDevProxy *p = proxy();
    p->s43(a, b);
}

void CGBluetoothDevCtrl::fwd2()
{
    CGBluetoothDevProxy *p = proxy();
    p->s5();
}

void CGBluetoothDevCtrl::fwd3()
{
    CGBluetoothDevProxy *p = proxy();
    p->s8();
}

void CGBluetoothDevCtrl::fwd4()
{
    CGBluetoothDevProxy *p = proxy();
    p->s7();
}

void CGBluetoothDevCtrl::fwd5(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s9(a);
}

void CGBluetoothDevCtrl::fwd6(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s10(a);
}

void CGBluetoothDevCtrl::fwd7(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s13(a);
}

void CGBluetoothDevCtrl::fwd8(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s6(a);
}

void CGBluetoothDevCtrl::fwd9(int a, int b)
{
    CGBluetoothDevProxy *p = proxy();
    p->s11(); p->s12(b);
}

void CGBluetoothDevCtrl::fwd10(int a, int b)
{
    CGBluetoothDevProxy *p = proxy();
    p->s54(a, b);
}

void CGBluetoothDevCtrl::fwd12(int a, int b)
{
    CGBluetoothDevProxy *p = proxy();
    p->s45(a, b);
}

void CGBluetoothDevCtrl::fwd13(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s46(a);
}

void CGBluetoothDevCtrl::fwd14(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s48(a);
}

void CGBluetoothDevCtrl::fwd15(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s49(a);
}

void CGBluetoothDevCtrl::fwd16(int a, int b)
{
    CGBluetoothDevProxy *p = proxy();
    p->s57(a, b);
}

void CGBluetoothDevCtrl::fwd17(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s58(a);
}

void CGBluetoothDevCtrl::fwd18(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s59(a);
}

void CGBluetoothDevCtrl::fwd19(int a, short b, int c)
{
    CGBluetoothDevProxy *p = proxy();
    p->s55(a, b, c);
}

void CGBluetoothDevCtrl::fwd20(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s56(a);
}

void CGBluetoothDevCtrl::fwd21(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s47(a);
}

void CGBluetoothDevCtrl::fwd22(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s50(a);
}

void CGBluetoothDevCtrl::fwd23(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s52(a);
}

void CGBluetoothDevCtrl::fwd24(int a)
{
    CGBluetoothDevProxy *p = proxy();
    p->s15(); p->s60(a);
}

void CGBluetoothDevCtrl::fwd11(short a)
{
    m_178 = 0;
    proxy()->s51(a);
}


void CGBluetoothDevCtrl::fwdStrings(const CHBString &a, const CHBString &b, const CHBString &c)
{
    CBTStrings3 strings;
    strings.m_a = a;
    strings.m_b = b;
    strings.m_c = c;
    proxy()->s14(strings);
}

void CGBluetoothDevCtrl::fwdTrace(int a)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrlSet, a);
    m_174 = 0;
    proxy()->s44(a);
}

void CGBluetoothDevCtrl::fwdPasskey(const CBTDevice &device, int required, const CHBString &name)
{
    CHBTrace trace(&traceDevCtrl);
    CBTPasskeyStatus status;
    status.required = required;
    status.device = device;
    status.name = name;
    proxy()->s16(status);
}

void CGBluetoothDevCtrl::fwdNop()
{
}

void CGBluetoothDevCtrl::fwdState(int a)
{
    CHBTrace trace(&traceDevCtrl);
    m_16c = a;
    if (m_164 == 0)
        hbAssertFailed(133, sourceFileDevCtrl);
    else
        m_164->notify(a);
    if (m_16c == 0) {
        trace.info(msgDevCtrlOff);
        m_170 = 0;
        proxy()->notifyState(0xc0000008);
        vf59();
    } else {
        trace.info(msgDevCtrlOn);
    }
}

void CGBluetoothDevCtrl::fwdChange(int a)
{
    CHBTrace trace(&traceDevCtrl);
    if (a != m_17c.value || m_170 == 0) {
        m_17c.value = a;
        m_170 = 1;
        proxy()->s4(a);
        if (m_164 == 0)
            hbAssertFailed(175, sourceFileDevCtrl);
        else
            m_164->onChange(a);
        if (a != 1)
            vf59();
    } else {
        trace.info(msgDevCtrlSame);
    }
}
