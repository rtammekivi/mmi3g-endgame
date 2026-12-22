/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN11CPDiagnosisD0Ev=0x086f2894 _ZN11CPDiagnosisD1Ev=0x086f2a0c _ZTV11CPDiagnosis=0x095d0e04 _ZN11CDiagFblockD2Ev=0x08fd3954 _ZN13CTimerHandlerD2Ev=0x080753b4 _ZN13COnOffHandlerD2Ev=0x08182f1c _ZN13CDiagObserverD2Ev=0x08c55ed0 _ZN14CPowerObserverD2Ev=0x0871a394 _ZN13CLockObserverD2Ev=0x08706eec _ZN13CTriggerPanelD2Ev=0x086f1e20 _ZN11CDiagStreamD1Ev=0x0807d524 _ZN15CDiagFunctionsD1Ev=0x086f2828 _ZN14CDiagFunctionsD1Ev=0x086f2828 */
#pragma interface

class CDiagService {
public:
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
};

class CDiagAnswers {
public:
    virtual void a0();
    virtual void a1();
    int m_4;
};

class CDiagFblock : public CDiagService, public CDiagAnswers {
public:
    ~CDiagFblock();
};

class CTimerHandler {
public:
    ~CTimerHandler();
    virtual void t0();
    virtual void t1();
    int m_4[4];
};

class COnOffHandler {
public:
    ~COnOffHandler();
    virtual void o0();
    virtual void o1();
    virtual void o2();
    int m_4[3];
};

class CDiagObserver {
public:
    ~CDiagObserver();
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    int m_4[26];
};

class CPowerObserver {
public:
    ~CPowerObserver();
    virtual void p0();
    virtual void p1();
    virtual void p2();
    int m_4[3];
};

class CLockObserver {
public:
    ~CLockObserver();
    virtual void l0();
    virtual void l1();
    virtual void l2();
    int m_4[3];
};

class CTriggerPanel {
public:
    ~CTriggerPanel();
    virtual void g0();
    virtual void g1();
    virtual void g2();
    void close() __asm__("FUN_086f17cc");
    int m_4[3];
};

class CDiagStream {
public:
    ~CDiagStream();
    int m_0[6];
};

class CDiagFunctions {
public:
    ~CDiagFunctions();
    int m_0[4];
};

struct CPowerSubject {
    void detach(CPowerObserver *observer) __asm__("FUN_08719618");
    void release() __asm__("FUN_08719590");
};

struct CLockSubject {
    void detach(CLockObserver *observer) __asm__("FUN_08706958");
    void release() __asm__("FUN_087068fc");
};

class CPDiagnosis : public CDiagFblock, public CTimerHandler, public COnOffHandler, public CDiagObserver, public CPowerObserver, public CLockObserver, public CTriggerPanel {
public:
    virtual ~CPDiagnosis();
    CDiagStream m_stream;
    int m_e4[2];
    CPowerSubject *m_power;
    CLockSubject *m_lock;
    int m_f4[3];
    CDiagFunctions m_functions;
};

CPDiagnosis::~CPDiagnosis()
{
    m_power->detach(this);
    m_power->release();
    m_lock->detach(this);
    m_lock->release();
    close();
}
