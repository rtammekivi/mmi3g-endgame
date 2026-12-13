/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CBTStrings3C1Ev=0x08fafe5c _ZN11CBTStrings3D1Ev=0x08fafebc _ZN9CHBStringD1Ev=0x08077774 _ZN9CBTHandleD1Ev=0x0807d524 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CBTPasskeyStatusC1Ev=0x08faff34 _ZN16CBTPasskeyStatusD1Ev=0x08faff60 */
#include "CHBTrace.h"
#include "CBluetoothPresCtrl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const CHBTraceInfo traceDevCtrl __asm__("d_09d76b84");
extern const char msgDevCtrlSet[] __asm__("s_09938f44");
extern const char sourceFileDevCtrl[] __asm__("s_09938eb0");
extern const char msgDevCtrlOff[] __asm__("s_09938ec8");
extern const char msgDevCtrlOn[] __asm__("s_09938ef0");
extern const char msgDevCtrlSame[] __asm__("s_09938f14");
extern const char msgDevCtrlInit[] __asm__("s_09938e88");
extern const char devCtrlData[] __asm__("d_09938b29");

struct CBTCtx;

struct CBTHandle {
    ~CBTHandle();
    char m_b[24];
};

void *ctxMember(CBTCtx *c) __asm__("FUN_08ff93a2");
int ctxEnabled(void *p) __asm__("FUN_08ff5508");
void *ctxMember2(CBTCtx *c) __asm__("FUN_08ff93f2");
int ctxStart(void *p) __asm__("FUN_08ff6430");
extern const char msgDevCtrl28A[] __asm__("s_0993a5d0");
extern const char msgDevCtrl28B[] __asm__("s_0993a608");
void *ctxMember3(CBTCtx *c) __asm__("FUN_08ff94ba");
int ctxFn3(void *p) __asm__("FUN_08ff8770");
extern const char msgDevCtrl30A[] __asm__("s_09939a48");
extern const char msgDevCtrl30B[] __asm__("s_09939af0");
struct CBTQuad {
    int w0;
    int w1;
    int w2;
    int w3;
};
extern const char msgDevCtrl31A[] __asm__("s_099396d8");
extern const char msgDevCtrl31B[] __asm__("s_09939714");
extern const char msgDevCtrl31C[] __asm__("s_09939758");
const char *reqName31(int v) __asm__("FUN_093a49dc");
void *ctxMember5(CBTCtx *c) __asm__("FUN_08ff929e");
int ctxFn6(void *p) __asm__("FUN_08ff3010");
extern const char msgDevCtrl32A[] __asm__("s_0993a540");
extern const char msgDevCtrl32B[] __asm__("s_0993a57c");
void *ctxMember6(CBTCtx *c) __asm__("FUN_08ff92c6");
int ctxApply2(void *p, const CBTHandle &h) __asm__("FUN_08f84d98");
int ctxFn7(void *p) __asm__("FUN_08ff33b8");
extern const char msgDevCtrl33A[] __asm__("s_09939fac");
extern const char msgDevCtrl33B[] __asm__("s_09939ff4");
void *ctxMember33(CBTCtx *c) __asm__("FUN_08ff92da");
int ctxApply33(void *p, const CBTHandle &h) __asm__("FUN_08f84df0");
int ctxFn33(void *p) __asm__("FUN_08ff37a4");
extern const char msgDevCtrl34A[] __asm__("s_09939204");
extern const char msgDevCtrl34B[] __asm__("s_09939248");
void *ctxMember34(CBTCtx *c) __asm__("FUN_08ff938e");
int ctxApply34(void *p, const CBTHandle &h) __asm__("FUN_08f851b8");
int ctxFn34(void *p) __asm__("FUN_08ff511c");
extern const char msgDevCtrl35A[] __asm__("s_09939548");
extern const char msgDevCtrl35B[] __asm__("s_099395a0");
void *ctxMember35(CBTCtx *c) __asm__("FUN_08ff947e");
int ctxApply35(void *p, const CBTHandle &h) __asm__("FUN_08f85514");
int ctxCall35(void *p, int v) __asm__("FUN_08f8556c");
int ctxFn35(void *p) __asm__("FUN_08ff7f80");
extern const char msgDevCtrl36A[] __asm__("s_099390c8");
extern const char msgDevCtrl36B[] __asm__("s_09939108");
void *ctxMember36(CBTCtx *c) __asm__("FUN_08ff92ee");
int ctxStr36(void *p, const CHBString &s) __asm__("FUN_08f84e48");
int ctxApply36(void *p, const CBTHandle &h) __asm__("FUN_08f84ea0");
int ctxSet36(void *p, int v) __asm__("FUN_08f84ef8");
int ctxSet36b(void *p, int v) __asm__("FUN_08f84f50");
int ctxFn36(void *p) __asm__("FUN_08ff3c84");
extern const char msgDevCtrl37A[] __asm__("s_0993a054");
extern const char msgDevCtrl37B[] __asm__("s_0993a0a4");
extern const char devKindBlob[] __asm__("d_09931383");
void *ctxMember37(CBTCtx *c) __asm__("FUN_08ff9442");
int ctxApply37(void *p, const CBTHandle &h) __asm__("FUN_08f8535c");
int ctxCall37(void *p, const CHBString &v) __asm__("FUN_08f853b4");
int ctxFn37(void *p) __asm__("FUN_08ff6f7c");
extern const char msgDevCtrl38A[] __asm__("s_09938fa0");
extern const char msgDevCtrl38B[] __asm__("s_09938ffc");
extern const char msgDevCtrlSink[] __asm__("s_09939e60");
extern const char msgDevCtrlSinkErr[] __asm__("s_09939e94");
extern const char msgDevCtrlNoCtx[] __asm__("s_09939050");
extern const char msgDevCtrlNoCtxErr[] __asm__("s_09939080");
int ctxRelease(void *p) __asm__("FUN_08c6d43a");
int ctxApply(void *p, const CBTHandle &h) __asm__("FUN_08f85210");

struct CBTSource {
    CBTHandle get() __asm__("FUN_08f6e7f0");
};

struct CBTDeviceView {
    CBTHandle handle() const __asm__("FUN_08f6e7f0");
};


extern const char msgReq1A[] __asm__("s_099397b0");
extern const char msgReq1B[] __asm__("s_099397f4");
extern const char msgReq2A[] __asm__("s_0993985c");
extern const char msgReq2B[] __asm__("s_09939898");
const char *reqName2(int v) __asm__("FUN_093a4a1c");
extern const char msgReq3A[] __asm__("s_099398fc");
extern const char msgReq3B[] __asm__("s_09939940");
const char *reqName3(int v) __asm__("FUN_093a4b78");
extern const char msgReq4A[] __asm__("s_099399a4");
extern const char msgReq4B[] __asm__("s_099399e4");
const char *reqName4(int v) __asm__("FUN_093a4a74");
extern const char msgReq5A[] __asm__("s_09939b50");
extern const char msgReq5B[] __asm__("s_09939b94");
const char *reqName5(int v) __asm__("FUN_093a4ad8");
extern const char msgReq6A[] __asm__("s_09939f00");
extern const char msgReq6B[] __asm__("s_09939f44");
const char *reqName6(const CBTDevice & v) __asm__("FUN_08f6ee72");

struct CGBluetoothDevValue {
    int value;
};

class CGBluetoothDevListener {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void onChange(int value);
    void notify(int value) __asm__("FUN_08f82aa0");
    void listen30(const CBTQuad &a, const CBTQuad &b) __asm__("FUN_08f82dc8");
    void listen1(const CHBString &v) __asm__("FUN_08f8303c");
    void listen2(int v) __asm__("FUN_08f82d2c");
    void listen3(int v) __asm__("FUN_08f82e80");
    void listen4(int v) __asm__("FUN_08f82f1c");
    void listen5(int v) __asm__("FUN_08f82fc0");
    void listen6(const CBTDevice &v) __asm__("FUN_08f8307c");
    void enableBluetooth(int switchOn) __asm__("FUN_08f82af8");
};

struct CBTStrings3 {
    CBTStrings3();
    ~CBTStrings3();
    CHBString m_a;
    CHBString m_b;
    CHBString m_c;
};

class CGBluetoothDevNotifier {
public:
    virtual void n0();
    virtual void n1();
    virtual void n2();
    int m_4;
    int m_8;
};

class CGBluetoothDevProxy {
public:
    void notifyState(unsigned code) __asm__("FUN_08fb0a70");
    const int &mode() const { return *(int *)((char *)this + 108); }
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
    virtual void s53(const int &);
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
    virtual void vf59() __asm__("FUN_08f858a0");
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
    int isActive() __asm__("FUN_08f85974");
    void fwd25(int a) __asm__("FUN_08f85e50");
    void fwd26() __asm__("FUN_08f863f8");
    void fwd27() __asm__("FUN_08f87840");
    void fwd28() __asm__("FUN_08f88788");
    void fwd38(const CBTDevice &d, const CHBString &b, const int &c) __asm__("FUN_08f86288");
    void fwd37(const CBTDevice &d, const CHBString &b) __asm__("FUN_08f87aec");
    void fwd36(const CBTDevice &d) __asm__("FUN_08f864b8");
    void fwd35(const CBTDevice &d, const int &b) __asm__("FUN_08f86e44");
    void fwd34(const CBTDevice &d) __asm__("FUN_08f8671c");
    void fwd33(const CBTDevice &d) __asm__("FUN_08f879c4");
    void fwd32(const CBTDevice &d) __asm__("FUN_08f88660");
    void fwd31(const int &a) __asm__("FUN_08f870e8");
    void fwd30(const CBTQuad &a, const CBTQuad &b) __asm__("FUN_08f87504");
    void req1(const CHBString &a) __asm__("FUN_08f871ec");
    void req2(const int &a) __asm__("FUN_08f872ac");
    void req3(const int &a) __asm__("FUN_08f87374");
    void req4(const int &a) __asm__("FUN_08f8743c");
    void req5(const int &a) __asm__("FUN_08f875f4");
    void req6(const CBTDevice &a) __asm__("FUN_08f878fc");
    void req7(const unsigned char &max, const unsigned short &time) __asm__("FUN_08f86f84");
    void fwd40() __asm__("FUN_08f86624");
    void requestEnableBluetooth(const int &switchOn) __asm__("FUN_08f876bc");

private:
    int m_4[4];
    CGBluetoothDevProxy *proxy() { return (CGBluetoothDevProxy *)((char *)this + 20); }
    char m_pad[0x80 - 20];
    int m_80;
    const int &mode() const { return m_80; }
    char m_pad2[0x15c - 0x84];
    void *m_15c;
    CBTCtx *m_160;
    CGBluetoothDevListener *m_164;
    CGBluetoothDevNotifier *m_168;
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

static inline int differs(unsigned a, unsigned b)
{
    return a != b;
}

void CGBluetoothDevCtrl::vf59()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrlInit);
    const unsigned *a = (const unsigned *)(devCtrlData + 0x2d3);
    for (unsigned i = 0; i < 13; i++) {
        unsigned code = a[i];
        if (code != 0xc0000008)
            proxy()->notifyState(code);
    }
    const unsigned *b = (const unsigned *)(devCtrlData + 0x28b);
    for (unsigned i = 0; i < 18; i++) {
        unsigned code = b[i];
        if (differs(code, 0x80000005) & differs(code, 0x8000000b))
            proxy()->notifyState(code);
    }
    m_178 = 0;
    if (m_168 == 0)
        hbAssertFailed(111, sourceFileDevCtrl);
    else
        m_168->n2();
}

int CGBluetoothDevCtrl::isActive()
{
    int result = 0;
    if (m_16c) {
        if (mode() == 1)
            result = 1;
    }
    return result;
}

void CGBluetoothDevCtrl::fwd25(int a)
{
    if (a == 1) {
        if (m_160 == 0)
            hbAssertFailed(285, sourceFileDevCtrl);
        else {
            void *ctx = ctxMember(m_160);
            {
                CBTHandle h = ((CBTSource *)((char *)this + 0x180))->get();
                ctxApply(ctx, h);
            }
            ctxEnabled(ctxMember(m_160));
            ctxRelease(ctxMember(m_160));
        }
    } else {
        proxy()->s46(a);
    }
}

void CGBluetoothDevCtrl::fwd26()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrlNoCtx);
    if (m_160) {
        ctxStart(ctxMember2(m_160));
        ctxRelease(ctxMember2(m_160));
    } else {
        hbAssertFailed(414, sourceFileDevCtrl);
        trace.error(msgDevCtrlNoCtxErr);
        proxy()->notifyState(0x80000010);
    }
}

void CGBluetoothDevCtrl::req1(const CHBString &a)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgReq1A, a.c_str());
    CGBluetoothDevListener *l = m_164;
    int ok = 0;
    if (l == 0)
        hbAssertFailed(0x2d1, sourceFileDevCtrl);
    else
        ok = isActive();
    if (ok)
        l->listen1(a);
    else {
        trace.error(msgReq1B);
        proxy()->notifyState(0xc0000002);
    }
}

void CGBluetoothDevCtrl::req2(const int &a)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgReq2A, reqName2(a));
    CGBluetoothDevListener *l = m_164;
    int ok = 0;
    if (l == 0)
        hbAssertFailed(0x2e2, sourceFileDevCtrl);
    else
        ok = isActive();
    if (ok)
        l->listen2(a);
    else {
        trace.error(msgReq2B);
        proxy()->notifyState(0xc0000000);
    }
}

void CGBluetoothDevCtrl::req3(const int &a)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgReq3A, reqName3(a));
    CGBluetoothDevListener *l = m_164;
    int ok = 0;
    if (l == 0)
        hbAssertFailed(0x2f3, sourceFileDevCtrl);
    else
        ok = isActive();
    if (ok)
        l->listen3(a);
    else {
        trace.error(msgReq3B);
        proxy()->notifyState(0xc0000003);
    }
}

void CGBluetoothDevCtrl::req4(const int &a)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgReq4A, reqName4(a));
    CGBluetoothDevListener *l = m_164;
    int ok = 0;
    if (l == 0)
        hbAssertFailed(0x304, sourceFileDevCtrl);
    else
        ok = isActive();
    if (ok)
        l->listen4(a);
    else {
        trace.error(msgReq4B);
        proxy()->notifyState(0xc0000004);
    }
}

void CGBluetoothDevCtrl::req5(const int &a)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgReq5A, reqName5(a));
    CGBluetoothDevListener *l = m_164;
    int ok = 0;
    if (l == 0)
        hbAssertFailed(0x329, sourceFileDevCtrl);
    else
        ok = isActive();
    if (ok)
        l->listen5(a);
    else {
        trace.error(msgReq5B);
        proxy()->notifyState(0xc0000007);
    }
}

void CGBluetoothDevCtrl::req6(const CBTDevice &a)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgReq6A, reqName6(a));
    CGBluetoothDevListener *l = m_164;
    int ok = 0;
    if (l == 0)
        hbAssertFailed(0x38c, sourceFileDevCtrl);
    else
        ok = isActive();
    if (ok)
        l->listen6(a);
    else {
        trace.error(msgReq6B);
        proxy()->notifyState(0xc0000009);
    }
}

void CGBluetoothDevCtrl::fwd27()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrlSink);
    CGBluetoothDevNotifier *n = m_168;
    if (n == 0) {
        hbAssertFailed(891, sourceFileDevCtrl);
        goto fail;
    }
    if (!isActive())
        goto fail;
    proxy()->s53(n->m_8);
    goto done;
fail:
    trace.error(msgDevCtrlSinkErr);
    proxy()->notifyState(0x80000004);
done:;
}

void CGBluetoothDevCtrl::fwd28()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrl28A);
    if (m_168 == 0) {
        hbAssertFailed(1252, sourceFileDevCtrl);
        goto fail;
    }
    if (!isActive())
        goto fail;
    {
        void *p = ctxMember3(m_160);
        ctxFn3(p);
        ctxRelease(p);
    }
    goto done;
fail:
    trace.error(msgDevCtrl28B);
    proxy()->notifyState(0x80000011);
done:;
}

void CGBluetoothDevCtrl::fwd30(const CBTQuad &a, const CBTQuad &b)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrl30A, a.w0, a.w1, a.w3, a.w2, b.w0, b.w1, b.w3, b.w2);
    CGBluetoothDevListener *l = m_164;
    if (l == 0) {
        hbAssertFailed(791, sourceFileDevCtrl);
        goto fail;
    }
    if (!isActive())
        goto fail;
    l->listen30(a, b);
    goto done;
fail:
    trace.error(msgDevCtrl30B);
    proxy()->notifyState(0xc0000006);
    proxy()->notifyState(0xc0000005);
done:;
}

void CGBluetoothDevCtrl::fwd31(const int &a)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrl31A, reqName31(a));
    if (m_160 == 0) {
        hbAssertFailed(696, sourceFileDevCtrl);
        goto fail;
    }
    if (m_168 == 0) {
        hbAssertFailed(696, sourceFileDevCtrl);
        goto fail;
    }
    if (!isActive())
        goto fail;
    if (m_178) {
        ctxFn6(ctxMember5(m_160));
        ctxRelease(ctxMember5(m_160));
    } else
        trace.warning(msgDevCtrl31B);
    goto done;
fail:
    trace.error(msgDevCtrl31C);
done:;
}

void CGBluetoothDevCtrl::fwd32(const CBTDevice &d)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrl32A, d.getAddress().c_str());
    if (m_160 == 0) {
        hbAssertFailed(1232, sourceFileDevCtrl);
        goto fail;
    }
    if (!isActive())
        goto fail;
    {
        void *p = ctxMember6(m_160);
        {
            CBTHandle h = ((const CBTDeviceView &)d).handle();
            ctxApply2(p, h);
        }
        ctxFn7(ctxMember6(m_160));
        ctxRelease(ctxMember6(m_160));
    }
    goto done;
fail:
    trace.error(msgDevCtrl32B);
    proxy()->notifyState(0x8000000f);
done:;
}

void CGBluetoothDevCtrl::fwd33(const CBTDevice &d)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrl33A, d.getAddress().c_str());
    if (m_160 == 0) {
        hbAssertFailed(0x39e, sourceFileDevCtrl);
        goto fail;
    }
    if (!isActive())
        goto fail;
    {
        void *p = ctxMember33(m_160);
        {
            CBTHandle h = ((const CBTDeviceView &)d).handle();
            ctxApply33(p, h);
        }
        ctxFn33(ctxMember33(m_160));
        ctxRelease(ctxMember33(m_160));
    }
    goto done;
fail:
    trace.error(msgDevCtrl33B);
    proxy()->notifyState(0x80000008);
done:;
}

void CGBluetoothDevCtrl::fwd34(const CBTDevice &d)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrl34A, d.getAddress().c_str());
    if (m_160 == 0) {
        hbAssertFailed(0x1db, sourceFileDevCtrl);
        goto fail;
    }
    if (!isActive())
        goto fail;
    {
        void *p = ctxMember34(m_160);
        {
            CBTHandle h = ((const CBTDeviceView &)d).handle();
            ctxApply34(p, h);
        }
        ctxFn34(ctxMember34(m_160));
        ctxRelease(ctxMember34(m_160));
        *(CBTDevice *)((char *)this + 0x180) = d;
    }
    goto done;
fail:
    trace.error(msgDevCtrl34B);
    proxy()->notifyState(0x80000009);
done:;
}

void CGBluetoothDevCtrl::fwd35(const CBTDevice &d, const int &b)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrl35A, d.getAddress().c_str(), b);
    if (m_160 == 0) {
        hbAssertFailed(645, sourceFileDevCtrl);
        goto fail;
    }
    if (!isActive())
        goto fail;
    {
        void *p = ctxMember35(m_160);
        {
            CBTHandle h = ((const CBTDeviceView &)d).handle();
            ctxApply35(p, h);
        }
        ctxCall35(ctxMember35(m_160), b);
        ctxFn35(ctxMember35(m_160));
        ctxRelease(ctxMember35(m_160));
    }
    goto done;
fail:
    trace.error(msgDevCtrl35B);
    proxy()->notifyState(0x80000007);
done:;
}

void CGBluetoothDevCtrl::fwd36(const CBTDevice &d)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrl36A, d.getAddress().c_str());
    if (m_160 == 0) {
        hbAssertFailed(433, sourceFileDevCtrl);
        goto fail;
    }
    if (!isActive())
        goto fail;
    {
        {
            CHBString empty;
            ctxStr36(ctxMember36(m_160), empty);
        }
        void *p = ctxMember36(m_160);
        {
            CBTHandle h = ((const CBTDeviceView &)d).handle();
            ctxApply36(p, h);
        }
        ctxSet36(ctxMember36(m_160), 1);
        ctxSet36b(ctxMember36(m_160), 0);
        ctxFn36(ctxMember36(m_160));
        ctxRelease(ctxMember36(m_160));
    }
    goto done;
fail:
    trace.error(msgDevCtrl36B);
    proxy()->notifyState(0x80000002);
done:;
}

void CGBluetoothDevCtrl::fwd37(const CBTDevice &d, const CHBString &b)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrl37A, d.getAddress().c_str(), b.c_str());
    if (m_160 == 0) {
        hbAssertFailed(947, sourceFileDevCtrl);
        goto fail;
    }
    if (!isActive())
        goto fail;
    int kind = ((const int *)&d)[1];
    if (*(const int *)(devKindBlob + 17) != kind) {
        hbAssertFailed(947, sourceFileDevCtrl);
        goto fail;
    }
    if (b.isEmpty()) {
        hbAssertFailed(947, sourceFileDevCtrl);
        goto fail;
    }
    {
        void *p = ctxMember37(m_160);
        {
            CBTHandle h = ((const CBTDeviceView &)d).handle();
            ctxApply37(p, h);
        }
        ctxCall37(ctxMember37(m_160), b);
        ctxFn37(ctxMember37(m_160));
        ctxRelease(ctxMember37(m_160));
    }
    goto done;
fail:
    trace.error(msgDevCtrl37B);
    proxy()->notifyState(0x8000000a);
done:;
}

void CGBluetoothDevCtrl::fwd38(const CBTDevice &d, const CHBString &b, const int &c)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrl38A, d.getAddress().c_str(), b.c_str(), c);
    if (m_160 == 0) {
        hbAssertFailed(392, sourceFileDevCtrl);
        goto fail;
    }
    if (!isActive())
        goto fail;
    {
        ctxStr36(ctxMember36(m_160), b);
        void *p = ctxMember36(m_160);
        {
            CBTHandle h = ((const CBTDeviceView &)d).handle();
            ctxApply36(p, h);
        }
        ctxSet36(ctxMember36(m_160), 0);
        ctxSet36b(ctxMember36(m_160), c);
        ctxFn36(ctxMember36(m_160));
        ctxRelease(ctxMember36(m_160));
    }
    goto done;
fail:
    trace.error(msgDevCtrl38B);
    proxy()->notifyState(0x80000002);
done:;
}

extern const char msgReq7A[] __asm__("s_099395f8");
extern const char msgReq7B[] __asm__("s_09939660");
void *ctxMember7(CBTCtx *c) __asm__("FUN_08ff929e");
int ctxApply7(void *p, short v) __asm__("FUN_08f84ce8");
int ctxApply7b(void *p, unsigned char v) __asm__("FUN_08f84d40");
int ctxFn7b(void *p) __asm__("FUN_08ff3028");
void ctxStartInquiry(void *p) __asm__("FUN_08f83ce0");

void CGBluetoothDevCtrl::req7(const unsigned char &max, const unsigned short &time)
{
    CHBTrace trace(&traceDevCtrl);
    short secs = (short)((((int)time * 1000 >> 7) + 5) / 10);
    trace.info(msgReq7A, max, time, secs);
    if (m_160 == 0 || m_168 == 0 || m_15c == 0) {
        hbAssertFailed(669, sourceFileDevCtrl);
        goto fail;
    }
    if (!isActive())
        goto fail;
    if (m_178)
        goto fail;
    ctxApply7(ctxMember7(m_160), (short)(secs << 7));
    ctxApply7b(ctxMember7(m_160), max);
    ctxFn7b(ctxMember7(m_160));
    ctxRelease(ctxMember7(m_160));
    m_178 = 1;
    ctxStartInquiry(m_15c);
    goto done;
fail:
    trace.error(msgReq7B, m_178);
    proxy()->notifyState(0x80000001);
done:;
}

extern const char msgDevCtrl40A[] __asm__("s_09939160");
extern const char msgDevCtrl40B[] __asm__("s_09939190");
extern const char msgDevCtrl40C[] __asm__("s_099391a8");
int ctxFn40(void *p) __asm__("FUN_08ff3c6c");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

void CGBluetoothDevCtrl::fwd40()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgDevCtrl40A);
    if (m_160 == 0) {
        hbAssertFailed(455, sourceFileDevCtrl);
        goto fail;
    }
    if (!isActive())
        goto fail;
    {
        void *p = ctxMember36(m_160);
        register int ok __asm__("r8") = 0;
        if (ctxFn40(p)) {
            if (ctxRelease(ctxMember36(m_160)))
                ok = 1;
        }
        if (!ok)
            hbCheckFailed(459, sourceFileDevCtrl, msgDevCtrl40B);
    }
    goto done;
fail:
    trace.error(msgDevCtrl40C);
    proxy()->notifyState(23);
done:;
}

extern const char msgEnableBt[] __asm__("s_09939bf8");
extern const char msgEnableBtBusy[] __asm__("s_09939c34");
extern const char msgEnableBtOn[] __asm__("s_09939c88");
extern const char msgEnableBtAlreadyOn[] __asm__("s_09939cd0");
extern const char msgEnableBtUnknown[] __asm__("s_09939d20");
extern const char msgEnableBtOff[] __asm__("s_09939d6c");
extern const char msgEnableBtAlreadyOff[] __asm__("s_09939db8");
extern const char msgEnableBtFailed[] __asm__("s_09939e08");

void CGBluetoothDevCtrl::requestEnableBluetooth(const int &switchOn)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgEnableBt, switchOn);
    if (m_164 == 0) {
        hbAssertFailed(0x33a, sourceFileDevCtrl);
        goto fail;
    }
    if (m_16c == 0)
        goto fail;
    if (m_174) {
        trace.warning(msgEnableBtBusy);
        proxy()->notifyState(0x80000006);
        goto done;
    }
    if (switchOn) {
        if (proxy()->mode() == 2) {
            trace.info(msgEnableBtOn);
            m_174 = 1;
            m_164->enableBluetooth(switchOn);
        } else if (proxy()->mode() == 1) {
            trace.warning(msgEnableBtAlreadyOn);
            proxy()->notifyState(0x80000006);
        } else {
            trace.warning(msgEnableBtUnknown);
            proxy()->notifyState(0x80000006);
        }
    } else {
        if (proxy()->mode() == 1) {
            trace.info(msgEnableBtOff);
            m_174 = 1;
            m_164->enableBluetooth(switchOn);
        } else if (proxy()->mode() == 2) {
            trace.warning(msgEnableBtAlreadyOff);
            proxy()->notifyState(0x80000006);
        } else {
            trace.warning(msgEnableBtUnknown);
            proxy()->notifyState(0x80000006);
        }
    }
    goto done;
fail:
    trace.error(msgEnableBtFailed);
    proxy()->notifyState(0x80000006);
done:;
}
