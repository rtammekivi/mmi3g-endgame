/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV28CPResourcePrioManagerDevImpl=0x095def64 _ZN28CPResourcePrioManagerDevImplD1Ev=0x08743c28 _ZN28CPResourcePrioManagerDevImplD0Ev=0x08743dc0 _ZN12CMostDevImplD2Ev=0x080753b4 _ZN18CMostEventListenerD2Ev=0x08c55ed0 _ZN20CMostControlListenerD2Ev=0x08de6c10 _ZN16CConnectionTableD1Ev=0x0904710c _ZN14CSourceManagerD1Ev=0x0874a724 _ZN14CPrioControlerD1Ev=0x087443e8 _ZN19CPAudi3GDiagnosticsD1Ev=0x08749cb8 _ZN16CStaticBlockListD1Ev=0x087448ac _ZN17CGeneralLogDevSetD1Ev=0x08744720 _ZN12CPrioChannelD1Ev=0x08743a00 */
#pragma interface


extern const char subsystemName[] __asm__("d_095df250");

void releaseSubsystem(const char *name) __asm__("FUN_08de7ba4");

class CMostDevImpl {
public:
    virtual ~CMostDevImpl();
    virtual void onEvent();

private:
    int m_4[4];
};

class CMostEventListener {
public:
    ~CMostEventListener();
    virtual void e0();
    virtual void e1();
    virtual void e2();
    virtual void e3();
    virtual void e4();
    virtual void e5();

private:
    int m_4[26];
};

class CMostControlRoot {
public:
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void c15();

private:
    int m_4[3];
};

class CMostNotificationRoot {
public:
    virtual void n0();
    virtual void n1();
    virtual void n2();
    virtual void n3();

private:
    int m_4[2];
};

class CMostControlListener : public CMostControlRoot, public CMostNotificationRoot {
public:
    ~CMostControlListener();
};

class CConnectionTable {
public:
    ~CConnectionTable();

private:
    int m_0[56];
};

class CSourceManager {
public:
    ~CSourceManager();

private:
    int m_0[9];
};

class CPrioControler {
public:
    ~CPrioControler();

private:
    int m_0[7];
};

class CPAudi3GDiagnostics {
public:
    ~CPAudi3GDiagnostics();

private:
    int m_0[39];
};

class CStaticBlockList {
public:
    ~CStaticBlockList();

private:
    int m_0[18];
};

class CGeneralLogDevSet {
public:
    ~CGeneralLogDevSet();

private:
    int m_0[3];
};

class CPrioChannel {
public:
    ~CPrioChannel();

private:
    int m_0[1];
};

class CSyncResourceManager {
public:
    virtual ~CSyncResourceManager();
};

class CPResourcePrioManagerDevImpl : public CMostDevImpl, public CMostEventListener, public CMostControlListener {
public:
    virtual ~CPResourcePrioManagerDevImpl();
    void operator delete(void *object) __asm__("FUN_0807e414");

private:
    CConnectionTable m_156;
    CSourceManager m_380;
    CPrioControler m_416;
    int m_444[6];
    int m_468;
    CPAudi3GDiagnostics m_472;
    CStaticBlockList m_628;
    CGeneralLogDevSet m_700;
    CSyncResourceManager *m_712;
    CSyncResourceManager *m_716;
    CSyncResourceManager *m_720;
    CSyncResourceManager *m_724;
    CSyncResourceManager *m_728;
    CPrioChannel m_732;
};

CPResourcePrioManagerDevImpl::~CPResourcePrioManagerDevImpl()
{
    if (m_712) {
        delete m_712;
        m_712 = 0;
    }
    if (m_716) {
        delete m_716;
        m_716 = 0;
    }
    if (m_720) {
        delete m_720;
        m_720 = 0;
    }
    if (m_724) {
        delete m_724;
        m_724 = 0;
    }
    if (m_728) {
        delete m_728;
        m_728 = 0;
    }
    if (m_468) {
        m_468 = 0;
        releaseSubsystem(subsystemName);
    }
}
