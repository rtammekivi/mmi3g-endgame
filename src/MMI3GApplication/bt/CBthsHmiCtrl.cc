/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN14CHmiStringPairC1Ev=0x0868ad8c _ZN14CHmiStringPairD1Ev=0x0868a5d8 _ZN7CHBListI9CHmiElemAEixEi=0x0882b630 _ZN7CHBListI9CHmiElemBEixEi=0x0882c708 _ZNK7CHBListI9CHmiElemCEixEi=0x0882ba94 _ZNK7CHBListI9CHmiElemDEixEi=0x0882c584 _ZNK7CHBListI9CHmiElemEEixEi=0x0882b824 _ZNK7CHBListI9CHmiElemFEixEi=0x0882b668 _ZNK7CHBListI9CHmiElemGEixEi=0x0882bcf8 _ZNK7CHBListI9CHmiElemHEixEi=0x0882c740 _ZN9CHBStringC1ERKS_=0x08078b38 _ZdaPv=0x0807e79c _Znaj=0x0807e760 _Z10hbListCopyI14CHmiStringPairEvPT_PKS1_i=0x0868c0a8 _ZN7CHBListI14CHmiStringPairE7reserveEi=0x088242c0 _ZN7CHBListI14CHmiStringPairE6resizeEiRKS0_=0x0882438c _ZN7CHBListI14CHmiStringPairE5clearEv=0x08824410 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CEnumName.h"
#include "CHBList.h"
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileHmiCtrl[] __asm__("s_09659c44");

class CBthsHmiCtrl;

class CBthsHmiProxy {
public:
    int req1(CBthsHmiCtrl *l, int a, int b) __asm__("FUN_087319f8");
    int req2(CBthsHmiCtrl *l, int a, int b) __asm__("FUN_08731b44");
    int req3(CBthsHmiCtrl *l, int a) __asm__("FUN_08731bbc");
    int req4(CBthsHmiCtrl *l, int a) __asm__("FUN_08731c14");
    void req5() __asm__("FUN_08731c68");
    void req6() __asm__("FUN_08731ca0");
    void req7() __asm__("FUN_08731dc0");
    int req8(CBthsHmiCtrl *l, int a, int b, int c) __asm__("FUN_08731e04");
    int req9(CBthsHmiCtrl *l, int a, int b, int c) __asm__("FUN_08731e80");
    void req10() __asm__("FUN_08731f7c");
    void req11() __asm__("FUN_08732c48");
    void req12() __asm__("FUN_08732ddc");
    void req13() __asm__("FUN_08731fc0");
    int req14(CBthsHmiCtrl *l, int a) __asm__("FUN_08731ff8");
    void req15() __asm__("FUN_0913bda8");
    int req16(CBthsHmiCtrl *l, int a) __asm__("FUN_09139a04");
};

class CBthsHmiCtrl {
public:
    int fwd1(int a, int b) __asm__("FUN_08824c98");
    int fwd2(int a, int b) __asm__("FUN_08824d18");
    int fwd3(int a) __asm__("FUN_08824d5c");
    int fwd4(int a) __asm__("FUN_08824d9c");
    void fwd5() __asm__("FUN_08824ddc");
    void fwd6() __asm__("FUN_08824e10");
    void fwd7() __asm__("FUN_08824ebc");
    int fwd8(int a, int b, int c) __asm__("FUN_08824ef0");
    int fwd9(int a, int b, int c) __asm__("FUN_08824f38");
    void fwd10() __asm__("FUN_08824f80");
    void fwd11() __asm__("FUN_08824fb4");
    void fwd12() __asm__("FUN_08824fe8");
    void fwd13() __asm__("FUN_0882501c");
    int fwd14(int a) __asm__("FUN_08825050");
    void fwd15() __asm__("FUN_08825090");
    int fwd16(int a) __asm__("FUN_08825100");
    int one1() __asm__("FUN_088253cc");
    int one2() __asm__("FUN_088253ec");
    unsigned char flag585() const __asm__("FUN_08825314");
    int convertA(const int &in, int &out) __asm__("FUN_08827e88");
    int convertB(const int &in, int &out) __asm__("FUN_08827fd4");
    int convertC(const int &in, int &out) __asm__("FUN_08828288");

private:
    int m_0[5];
    CBthsHmiProxy *m_proxy;
    char m_18[0x585 - 24];
    unsigned char m_585;
};

int CBthsHmiCtrl::one1()
{
    return 1;
}

int CBthsHmiCtrl::one2()
{
    return 1;
}

unsigned char CBthsHmiCtrl::flag585() const
{
    return m_585;
}

int CBthsHmiCtrl::convertA(const int &in, int &out)
{
    switch (in) {
    case 0:
        out = 0;
        break;
    case 1:
        out = 2;
        break;
    case 2:
        out = 5;
        break;
    case 3:
        out = 3;
        break;
    case 4:
        out = 3;
        break;
    case 5:
        out = 4;
        break;
    default:
        return 0;
    }
    return 1;
}

int CBthsHmiCtrl::convertB(const int &in, int &out)
{
    switch (in) {
    case 1:
    case 2:
    case 3:
        out = 1;
        break;
    case 0:
    case 4:
        out = 0;
        break;
    default:
        return 0;
    }
    return 1;
}

int CBthsHmiCtrl::convertC(const int &in, int &out)
{
    switch (in) {
    case 0:
        out = 18;
        break;
    case 1:
        out = 11;
        break;
    case 2:
        out = 0;
        break;
    case 9:
        out = 13;
        break;
    case 10:
        out = 14;
        break;
    case 3:
        out = 1;
        break;
    case 4:
        out = 2;
        break;
    case 5:
        out = 3;
        break;
    case 6:
        out = 4;
        break;
    case 7:
        out = 5;
        break;
    case 8:
        out = 6;
        break;
    case 11:
        out = 8;
        break;
    default:
        return 0;
    }
    return 1;
}

int CBthsHmiCtrl::fwd1(int a, int b)
{
    if (m_proxy)
        return m_proxy->req1(this, a, b);
    hbAssertFailed(0x4b5, sourceFileHmiCtrl);
    return 0;
}

int CBthsHmiCtrl::fwd2(int a, int b)
{
    if (m_proxy)
        return m_proxy->req2(this, a, b);
    hbAssertFailed(0x4f5, sourceFileHmiCtrl);
    return 0;
}

int CBthsHmiCtrl::fwd3(int a)
{
    if (m_proxy)
        return m_proxy->req3(this, a);
    hbAssertFailed(0x505, sourceFileHmiCtrl);
    return 0;
}

int CBthsHmiCtrl::fwd4(int a)
{
    if (m_proxy)
        return m_proxy->req4(this, a);
    hbAssertFailed(0x515, sourceFileHmiCtrl);
    return 0;
}

void CBthsHmiCtrl::fwd5()
{
    if (m_proxy == 0)
        hbAssertFailed(0x525, sourceFileHmiCtrl);
    else
        m_proxy->req5();
}

void CBthsHmiCtrl::fwd6()
{
    if (m_proxy == 0)
        hbAssertFailed(0x530, sourceFileHmiCtrl);
    else
        m_proxy->req6();
}

void CBthsHmiCtrl::fwd7()
{
    if (m_proxy == 0)
        hbAssertFailed(0x56b, sourceFileHmiCtrl);
    else
        m_proxy->req7();
}

int CBthsHmiCtrl::fwd8(int a, int b, int c)
{
    if (m_proxy)
        return m_proxy->req8(this, a, b, c);
    hbAssertFailed(0x576, sourceFileHmiCtrl);
    return 0;
}

int CBthsHmiCtrl::fwd9(int a, int b, int c)
{
    if (m_proxy)
        return m_proxy->req9(this, a, b, c);
    hbAssertFailed(0x586, sourceFileHmiCtrl);
    return 0;
}

void CBthsHmiCtrl::fwd10()
{
    if (m_proxy == 0)
        hbAssertFailed(0x5b1, sourceFileHmiCtrl);
    else
        m_proxy->req10();
}

void CBthsHmiCtrl::fwd11()
{
    if (m_proxy == 0)
        hbAssertFailed(0x5c1, sourceFileHmiCtrl);
    else
        m_proxy->req11();
}

void CBthsHmiCtrl::fwd12()
{
    if (m_proxy == 0)
        hbAssertFailed(0x5d1, sourceFileHmiCtrl);
    else
        m_proxy->req12();
}

void CBthsHmiCtrl::fwd13()
{
    if (m_proxy == 0)
        hbAssertFailed(0x5e1, sourceFileHmiCtrl);
    else
        m_proxy->req13();
}

int CBthsHmiCtrl::fwd14(int a)
{
    if (m_proxy)
        return m_proxy->req14(this, a);
    hbAssertFailed(0x5f1, sourceFileHmiCtrl);
    return 0;
}

void CBthsHmiCtrl::fwd15()
{
    if (m_proxy == 0)
        hbAssertFailed(0x121, sourceFileHmiCtrl);
    else
        m_proxy->req15();
}

int CBthsHmiCtrl::fwd16(int a)
{
    if (m_proxy)
        return m_proxy->req16(this, a);
    hbAssertFailed(0x1f8, sourceFileHmiCtrl);
    return 0;
}

void copyArrayCBthsHmiCtrl(int *dst, const int *src, int n) __asm__("FUN_0882cabc");

void copyArrayCBthsHmiCtrl(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileHmiCtrl);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

int thunkTarget1(char *self) __asm__("FUN_0883758c");
int thunkTarget2(char *self) __asm__("FUN_08832c98");
int thunkTarget3(char *self) __asm__("FUN_08833040");
int thunkTarget4(char *self, int a) __asm__("FUN_088361b0");
int thunkTarget5(char *self, int a) __asm__("FUN_08836194");

int thunk1(char *self) __asm__("FUN_08828dd8");
int thunk2(char *self) __asm__("FUN_08829304");
int thunk3(char *self) __asm__("FUN_08829394");
int thunk4(char *self, const int &a) __asm__("FUN_0882a42c");
int thunk5(char *self, const int &a) __asm__("FUN_0882af60");

int thunk1(char *self)
{
    return thunkTarget1(self + 0x18c);
}

int thunk2(char *self)
{
    return thunkTarget2(self + 0x4ac);
}

int thunk3(char *self)
{
    return thunkTarget3(self + 0x4ac);
}

int thunk4(char *self, const int &a)
{
    return thunkTarget4(self + 0x498, a);
}

int thunk5(char *self, const int &a)
{
    return thunkTarget5(self + 0x498, a);
}

extern const char msgTableEmpty[] __asm__("s_09659c58");
extern const char fmtNameValue[] __asm__("s_09659c88");

const char *hmiValueName(const CEnumName *table, int value) __asm__("FUN_08825140");

const char *hmiValueName(const CEnumName *table, int value)
{
    int n = 0;
    const CEnumName *p = table;
    const char *name;
    goto test;
loop:
    n++;
    if (value == p->value)
        return name;
    p++;
test:
    name = p->name;
    if (name != 0)
        goto loop;
    CHBString text;
    if (n == 0)
        text = msgTableEmpty;
    else
        text.format(fmtNameValue, table[n - 1].name, value);
    return text.c_str();
}

class HmiObject {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
};

extern const CHBTraceInfo traceEventBthsAbort __asm__("d_09cfca64");
extern const char msgEventBthsAbort[] __asm__("s_09659cbc");
extern const char msgSystemBusy[] __asm__("s_09659ce4");

struct HmiSlot {
    int m_0[3];
    HmiObject *m_obj;
};

int onEventBthsAbort(char *self) __asm__("FUN_0882533c");

int onEventBthsAbort(char *self)
{
    CHBTrace trace(&traceEventBthsAbort);
    trace.info(msgEventBthsAbort, *(unsigned char *)(self + 0x128));
    HmiSlot *slot = (HmiSlot *)(self + 0x57c);
    if (slot->m_obj) {
        trace.info(msgSystemBusy);
        if (slot->m_obj)
            slot->m_obj->slot3();
        slot->m_obj = 0;
    }
    return 1;
}

int reqTarget1(char *self, int a, int b, int c) __asm__("FUN_088376dc");
int reqTarget2(char *self, int a, int b) __asm__("FUN_0883d15c");
int reqTarget3(char *self, int a, int b, int c) __asm__("FUN_088382d8");
int reqTarget4(char *self, int a) __asm__("FUN_08838c90");
int reqTarget5(char *self, int a, int b) __asm__("FUN_08838e7c");
int reqTarget6(char *self, int a, int b) __asm__("FUN_08833650");

int request1(char *self, int a, int b, int c) __asm__("FUN_08828e80");
int request2(char *self, int a, int b) __asm__("FUN_08828ec0");
int request3(char *self, int a, int b, int c) __asm__("FUN_08828f6c");
int request4(char *self, int a) __asm__("FUN_08828fac");
int request5(char *self, int a, int b) __asm__("FUN_08829058");
int request6(char *self, int a, int b) __asm__("FUN_08829484");

int request1(char *self, int a, int b, int c)
{
    if (*(int *)(self + 0x588))
        return 0;
    *(int *)(self + 0x588) = c;
    return reqTarget1(self + 0x18c, a, b, c);
}

int request2(char *self, int a, int b)
{
    if (*(int *)(self + 0x588))
        return 0;
    *(int *)(self + 0x588) = b;
    return reqTarget2(self + 0x18c, a, b);
}

int request3(char *self, int a, int b, int c)
{
    if (*(int *)(self + 0x588))
        return 0;
    *(int *)(self + 0x588) = c;
    return reqTarget3(self + 0x18c, a, b, c);
}

int request4(char *self, int a)
{
    if (*(int *)(self + 0x588))
        return 0;
    *(int *)(self + 0x588) = a;
    return reqTarget4(self + 0x18c, a);
}

int request5(char *self, int a, int b)
{
    if (*(int *)(self + 0x588))
        return 0;
    *(int *)(self + 0x588) = b;
    return reqTarget5(self + 0x18c, a, b);
}

int request6(char *self, int a, int b)
{
    if (*(int *)(self + 0x588))
        return 0;
    *(int *)(self + 0x588) = b;
    return reqTarget6(self + 0x4ac, a, b);
}

struct CHmiStringPair {
    CHmiStringPair() __asm__("FUN_0868ad8c");
    ~CHmiStringPair() __asm__("FUN_0868a5d8");
    CHmiStringPair &operator=(const CHmiStringPair &other) __asm__("FUN_0868c070");
    CHBString first;
    CHBString second;
};

template void CHBList<CHmiStringPair>::reserve(int n);
template void CHBList<CHmiStringPair>::resize(int n, const CHmiStringPair &fill);
template void CHBList<CHmiStringPair>::clear();

struct CHmiElemA {
    char m_0[32];
};

template CHmiElemA &CHBList<CHmiElemA>::operator[](int i);

struct CHmiElemB {
    char m_0[8];
};

template CHmiElemB &CHBList<CHmiElemB>::operator[](int i);

struct CHmiElemC {
    char m_0[16];
};

template const CHmiElemC &CHBList<CHmiElemC>::operator[](int i) const;

struct CHmiElemD {
    char m_0[8];
};

template const CHmiElemD &CHBList<CHmiElemD>::operator[](int i) const;

struct CHmiElemE {
    char m_0[12];
};

template const CHmiElemE &CHBList<CHmiElemE>::operator[](int i) const;

struct CHmiElemF {
    char m_0[12];
};

template const CHmiElemF &CHBList<CHmiElemF>::operator[](int i) const;

struct CHmiElemG {
    char m_0[8];
};

template const CHmiElemG &CHBList<CHmiElemG>::operator[](int i) const;

struct CHmiElemH {
    char m_0[32];
};

template const CHmiElemH &CHBList<CHmiElemH>::operator[](int i) const;

extern const CHBTraceInfo tracehmiOnDisconnectReasonUpdate __asm__("d_09cfcd40");
extern const char msghmiOnDisconnectReasonUpdate[] __asm__("s_0965b4bc");
void hmiOnDisconnectReasonUpdate(char *self) __asm__("FUN_08828800");
extern const CHBTraceInfo tracehmiResponseSplitCall __asm__("d_09cfccb0");
extern const char msghmiResponseSplitCall[] __asm__("s_0965b5e0");
void hmiResponseSplitCall(char *self) __asm__("FUN_08828970");
extern const CHBTraceInfo tracehmiResponseInvalid __asm__("d_09cfcc80");
extern const char msghmiResponseInvalid[] __asm__("s_0965b64c");
void hmiResponseInvalid(char *self, int a) __asm__("FUN_08828a88");
extern const CHBTraceInfo tracehmiOnServiceCodeTypeUpdate __asm__("d_09cfca94");
extern const char msghmiOnServiceCodeTypeUpdate[] __asm__("s_0965c4ac");
void hmiOnServiceCodeTypeUpdate(char *self, const int &a) __asm__("FUN_0882b1d0");
extern const CHBTraceInfo tracehmiOnPbkGetBooks __asm__("d_09cfcb9c");
extern const char msghmiOnPbkGetBooks[] __asm__("s_0965b674");
int hmiTargetOnPbkGetBooks(char *self, int a) __asm__("FUN_08836db8");
int hmiOnPbkGetBooks(char *self, int a) __asm__("FUN_08828aec");
extern const CHBTraceInfo tracehmiOnPbkReadProperty __asm__("d_09cfcb90");
extern const char msghmiOnPbkReadProperty[] __asm__("s_0965b698");
int hmiTargetOnPbkReadProperty(char *self, int a, int b) __asm__("FUN_08836e60");
int hmiOnPbkReadProperty(char *self, int a, int b) __asm__("FUN_08828b64");
extern const CHBTraceInfo tracehmiOnPbkDelete __asm__("d_09cfcb6c");
extern const char msghmiOnPbkDelete[] __asm__("s_0965b70c");
int hmiTargetOnPbkDelete(char *self, int a, int b, int c) __asm__("FUN_08836f80");
int hmiOnPbkDelete(char *self, int a, int b, int c) __asm__("FUN_08828d50");
extern const CHBTraceInfo tracehmiOnPbkDeleteEntry __asm__("d_09cfcb78");
extern const char msghmiOnPbkDeleteEntry[] __asm__("s_0965b6e4");
int hmiTargetOnPbkDeleteEntry(char *self, int a, int b, int c, int d) __asm__("FUN_0883b60c");
int hmiOnPbkDeleteEntry(char *self, int a, int b, int c, int d) __asm__("FUN_08828cc4");

void hmiOnDisconnectReasonUpdate(char *self)
{
    CHBTrace trace(&tracehmiOnDisconnectReasonUpdate);
    trace.info(msghmiOnDisconnectReasonUpdate, *(unsigned char *)(self + 0x128));
}

void hmiResponseSplitCall(char *self)
{
    CHBTrace trace(&tracehmiResponseSplitCall);
    trace.info(msghmiResponseSplitCall, *(unsigned char *)(self + 0x128));
}

void hmiResponseInvalid(char *self, int a)
{
    CHBTrace trace(&tracehmiResponseInvalid);
    trace.info(msghmiResponseInvalid, *(unsigned char *)(self + 0x128), a);
}

void hmiOnServiceCodeTypeUpdate(char *self, const int &a)
{
    CHBTrace trace(&tracehmiOnServiceCodeTypeUpdate);
    trace.info(msghmiOnServiceCodeTypeUpdate, *(unsigned char *)(self + 0x128), a);
}

int hmiOnPbkGetBooks(char *self, int a)
{
    CHBTrace trace(&tracehmiOnPbkGetBooks);
    trace.info(msghmiOnPbkGetBooks, *(unsigned char *)(self + 0x128));
    return hmiTargetOnPbkGetBooks(self + 0x18c, a);
}

int hmiOnPbkReadProperty(char *self, int a, int b)
{
    CHBTrace trace(&tracehmiOnPbkReadProperty);
    trace.info(msghmiOnPbkReadProperty, *(unsigned char *)(self + 0x128));
    return hmiTargetOnPbkReadProperty(self + 0x18c, a, b);
}

int hmiOnPbkDelete(char *self, int a, int b, int c)
{
    CHBTrace trace(&tracehmiOnPbkDelete);
    trace.info(msghmiOnPbkDelete, *(unsigned char *)(self + 0x128));
    return hmiTargetOnPbkDelete(self + 0x18c, a, b, c);
}

int hmiOnPbkDeleteEntry(char *self, int a, int b, int c, int d)
{
    CHBTrace trace(&tracehmiOnPbkDeleteEntry);
    trace.info(msghmiOnPbkDeleteEntry, *(unsigned char *)(self + 0x128));
    return hmiTargetOnPbkDeleteEntry(self + 0x18c, a, b, c, d);
}

struct HmiGate {
    int m_0[3];
    int busy;
};

typedef int (*HmiVFn2)(char *, int, int);
typedef int (*HmiVFn3)(char *, int, int, int);
typedef int (*HmiVFn4)(char *, int, int, int, int);

int gateD(char *self, int a, int b) __asm__("FUN_08829424");
int gateE(char *self, int a, int b) __asm__("FUN_088291c4");
int gateF(char *self, int a, int b, int c) __asm__("FUN_088294c4");
int gateTargetD(char *self, int a, int b, int c) __asm__("FUN_088335cc");
int gateTargetE(char *self, int a, int b) __asm__("FUN_08834764");
int gateTargetF(char *self, int a, int b, int c) __asm__("FUN_088338f4");

int gateD(char *self, int a, int b)
{
    HmiGate *gate = (HmiGate *)(self + 0x57c);
    if (gate->busy) {
        char *proxy = *(char **)(self + 0x134);
        if (proxy)
            ((HmiVFn3)(*(int **)proxy)[0x144 / 4])(proxy, 0, 4, b);
        return 0;
    }
    gate->busy = b;
    return gateTargetD(self + 0x4ac, a, b, b);
}

int gateE(char *self, int a, int b)
{
    HmiGate *gate = (HmiGate *)(self + 0x57c);
    if (gate->busy) {
        char *proxy = *(char **)(self + 0x134);
        if (proxy)
            ((HmiVFn3)(*(int **)proxy)[0x150 / 4])(proxy, 0, 5, b);
        return 0;
    }
    gate->busy = b;
    return gateTargetE(self + 0x4ac, a, b);
}

int gateF(char *self, int a, int b, int c)
{
    HmiGate *gate = (HmiGate *)(self + 0x57c);
    if (gate->busy) {
        char *proxy = *(char **)(self + 0x134);
        if (proxy)
            ((HmiVFn2)(*(int **)proxy)[0x14c / 4])(proxy, 0, 4);
        return 0;
    }
    gate->busy = c;
    return gateTargetF(self + 0x4ac, a, b, c);
}

int gateG(char *self, int a) __asm__("FUN_08829098");
int gateTargetG(char *self, int a) __asm__("FUN_08834930");

int gateG(char *self, int a)
{
    HmiGate *gate = (HmiGate *)(self + 0x57c);
    if (gate->busy) {
        char *proxy = *(char **)(self + 0x134);
        if (proxy)
            ((HmiVFn4)(*(int **)proxy)[0xd0 / 4])(proxy, 0, 0, 5, a);
        return 0;
    }
    gate->busy = a;
    return gateTargetG(self + 0x4ac, a);
}

int gateStringA(char *self, int a, const CHBString &b, int c) __asm__("FUN_08828f00");
int gateStringB(char *self, int a, const CHBString &b, int c) __asm__("FUN_08828fec");
int gateStringC(char *self, int a, int b, const CHBString &c, int d, int e) __asm__("FUN_08828e04");
int gateStringTargetA(char *self, int a, CHBString b) __asm__("FUN_08837bb8");
int gateStringTargetB(char *self, int a, CHBString b) __asm__("FUN_0883bc74");
int gateStringTargetC(char *self, int a, int b, CHBString c, int d) __asm__("FUN_08837624");

int gateStringA(char *self, int a, const CHBString &b, int c)
{
    HmiGate *gate = (HmiGate *)(self + 0x57c);
    if (gate->busy)
        return 0;
    gate->busy = c;
    return gateStringTargetA(self + 0x18c, a, b);
}

int gateStringB(char *self, int a, const CHBString &b, int c)
{
    HmiGate *gate = (HmiGate *)(self + 0x57c);
    if (gate->busy)
        return 0;
    gate->busy = c;
    return gateStringTargetB(self + 0x18c, a, b);
}

int gateStringC(char *self, int a, int b, const CHBString &c, int d, int e)
{
    HmiGate *gate = (HmiGate *)(self + 0x57c);
    if (gate->busy)
        return 0;
    gate->busy = e;
    return gateStringTargetC(self + 0x18c, a, b, c, d);
}

extern const CHBTraceInfo traceUpdateCheck __asm__("d_09cfca88");
extern const char msgUpdateCheckWarn[] __asm__("s_0965c4f0");
extern const char msgUpdateCheckInfo[] __asm__("s_0965c540");

void updateCheck(char *self, const int &a, const int &b) __asm__("FUN_0882b234");

void updateCheck(char *self, const int &a, const int &b)
{
    CHBTrace trace(&traceUpdateCheck);
    if (b == 2 && a == 0) {
        trace.warning(msgUpdateCheckWarn);
        trace.info(msgUpdateCheckInfo);
        char *proxy = *(char **)(self + 0x134);
        if (proxy)
            ((int (*)(char *))(*(int **)proxy)[0x2ac / 4])(proxy);
    }
}

extern const CHBTraceInfo traceStatusA __asm__("d_09cfccf8");
extern const CHBTraceInfo traceStatusB __asm__("d_09cfcc98");
extern const char msgStatusA[] __asm__("s_0965be4c");
extern const char msgStatusB[] __asm__("s_0965bebc");
extern const char msgStatusUnknown[] __asm__("s_0965be8c");
extern const char msgStatusOther[] __asm__("s_0965bf00");

void statusA(char *self, const int &a) __asm__("FUN_0882a458");
void statusB(char *self, const int &a) __asm__("FUN_0882a4e0");

void statusA(char *self, const int &a)
{
    CHBTrace trace(&traceStatusA);
    trace.info(msgStatusA, *(unsigned char *)(self + 0x128));
    if (thunk4(self, a) == 17) {
        trace.info(msgStatusUnknown);
        return;
    }
}

void statusB(char *self, const int &a)
{
    CHBTrace trace(&traceStatusB);
    trace.info(msgStatusB, *(unsigned char *)(self + 0x128));
    if (thunk4(self, a) == 17) {
        trace.info(msgStatusUnknown);
        return;
    }
    trace.info(msgStatusOther);
}

class CHmiRequester {
public:
    void request(int id, bool start) __asm__("FUN_087309c8");
};

extern const CHBTraceInfo traceSuppService __asm__("d_09cfcadc");
extern const char msgSuppService[] __asm__("s_0965a8f4");
extern const char msgDataNotOk[] __asm__("s_0965a928");

void onSuppServiceResponseUpdate(char *self, int a, const int &b) __asm__("FUN_08826dd4");

void onSuppServiceResponseUpdate(char *self, int a, const int &b)
{
    CHBTrace trace(&traceSuppService);
    trace.info(msgSuppService, *(unsigned char *)(self + 0x128));
    if (b != 2)
        trace.info(msgDataNotOk);
    ((CHmiRequester *)(self + 0xa4))->request(0xc000000d, false);
}

extern const CHBTraceInfo traceHmiDebugA __asm__("d_09cfcac4");
extern const char msgHmiDebugA[] __asm__("s_0965a5f0");
extern const CHBTraceInfo traceHmiRequestBatch __asm__("d_09cfcaa0");
extern const char msgHmiRequestBatch[] __asm__("s_0965a834");

void hmiDebugA(char *self, const CHBString &a) __asm__("FUN_08825e74");
void hmiRequestBatch(char *self, bool start) __asm__("FUN_08826b20");

void hmiDebugA(char *self, const CHBString &a)
{
    CHBTrace trace(&traceHmiDebugA);
    if (trace.isEnabled(64))
        trace.debug(msgHmiDebugA, *(unsigned char *)(self + 0x128), a.c_str());
}

void hmiRequestBatch(char *self, bool start)
{
    CHBTrace trace(&traceHmiRequestBatch);
    trace.info(msgHmiRequestBatch, *(unsigned char *)(self + 0x128));
    CHmiRequester *requester = (CHmiRequester *)(self + 0xa4);
    requester->request(0x8000000d, start);
    requester->request(0x8000000e, start);
    requester->request(0x8000000f, start);
    requester->request(0x80000010, start);
}

struct HmiLink {
    char m_0[20];
    unsigned char index;
    char m_21[11];
    char *listener;
};

typedef int (*HmiListenerFn3)(char *, int, int);
typedef int (*HmiListenerFn4)(char *, int, int, int);

extern const CHBTraceInfo traceHmiNotifyA __asm__("d_09cfcea8");
extern const char msgHmiNotifyA[] __asm__("s_0965aac0");
extern const CHBTraceInfo traceHmiNotifyB __asm__("d_09cfce3c");
extern const char msgHmiNotifyB[] __asm__("s_0965b014");
extern const CEnumName hmiStateNames[] __asm__("d_0965ebf8");

void hmiPhoneRequest(char *self, int a) __asm__("FUN_08824ebc");
int hmiNotifyA(char *self, int a, int b) __asm__("FUN_08827838");
int hmiNotifyB(char *self, int a) __asm__("FUN_088280fc");

int hmiNotifyA(char *self, int a, int b)
{
    CHBTrace trace(&traceHmiNotifyA);
    HmiLink *link = (HmiLink *)(self + 0x114);
    trace.info(msgHmiNotifyA, link->index);
    hmiPhoneRequest(self + 0xa4, a);
    char *listener = link->listener;
    if (listener)
        ((HmiListenerFn3)(*(int **)listener)[140 / 4])(listener, 1, b);
    return 1;
}

int hmiNotifyB(char *self, int a)
{
    CHBTrace trace(&traceHmiNotifyB);
    HmiLink *link = (HmiLink *)(self + 0x114);
    int index = link->index;
    trace.info(msgHmiNotifyB, index, hmiValueName(hmiStateNames, *(int *)(self + 0x5fc + 20)));
    char *listener = link->listener;
    if (listener)
        ((HmiListenerFn4)(*(int **)listener)[116 / 4])(listener, *(int *)(self + 0x5fc + 20), 1, a);
    return 1;
}
