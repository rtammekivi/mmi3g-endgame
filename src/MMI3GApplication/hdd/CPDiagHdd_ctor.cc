/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimernwEj=0x0807e738 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CPDiagHddC1Ev=0x085e4620 _ZN14CSPDiagHddStubC2Ev=0x085f2660 _ZN18CErrorMemoryClientC2EPKc=0x09029b84 _ZN15CErrorMemoryAppC2Ev=0x0902da20 _ZN14CHddMgrClientAC2Ev=0x0852ce94 _ZN13CHddMgrClientC2Ev=0x0852ce94 _ZN18CPersistencyClientC2Ev=0x08527134 _ZN18CPersistenceClientC2Ev=0x0871a370 _ZN10CSmartTestC1Ev=0x085e4af0 _ZN8CIntListC1Ev=0x08073e7c _ZN8CIntListD1Ev=0x0804d504 _ZTV9CPDiagHdd=0x09593f58 _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN9CHBObjectD2Ev=0x080753b4 _ZdlPv=0x0807e414 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN9CPDiagHddD1Ev=0x085e3ffc _ZN9CPDiagHddD0Ev=0x085e3da4 _ZN14CSPDiagHddStubD2Ev=0x085f268c _ZN18CErrorMemoryClientD2Ev=0x09029bf0 _ZN15CErrorMemoryAppD2Ev=0x0902da4c _ZN13CHddMgrClientD2Ev=0x0852ceb8 _ZN18CPersistencyClientD2Ev=0x08527160 _ZN18CPersistenceClientD2Ev=0x0871a394 _ZN10CSmartTestD1Ev=0x085e4b06 */
#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CHBTimerEvent;

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processEvent(const CHBTimerEvent &event);

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void *operator new(unsigned size) throw();
    void start(int milliseconds, int repeat) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CIntList {
public:
    CIntList();
    ~CIntList();
    void append(const int &value) __asm__("FUN_0806bec8");

private:
    int m_0[4];
};

class CSPDiagHddStub {
public:
    CSPDiagHddStub();
    virtual ~CSPDiagHddStub();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();

private:
    int m_4[26];
};

class CErrorMemoryBase {
public:
    CErrorMemoryBase();
    virtual ~CErrorMemoryBase();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();

private:
    int m_4[3];
};

class CErrorMemoryListener {
public:
    CErrorMemoryListener();
    virtual ~CErrorMemoryListener();
    virtual void slot2();
    virtual void slot3();

private:
    int m_4[2];
};

class CErrorMemoryClient : public CErrorMemoryBase, public CErrorMemoryListener {
public:
    CErrorMemoryClient(const char *name);
    virtual ~CErrorMemoryClient();
    void registerErrors(const CIntList &errors, const CHBString &name) __asm__("FUN_0856f7c8");
    void unregisterErrors(const CHBString &name) __asm__("FUN_0856f7fc");
};

class CErrorMemoryApp {
public:
    CErrorMemoryApp();
    virtual ~CErrorMemoryApp();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();

private:
    int m_4[26];
};

class CHddMgrClient {
public:
    CHddMgrClient();
    virtual ~CHddMgrClient();
    virtual void slot2();

private:
    int m_4[3];
};

class CPersistencyClient {
public:
    CPersistencyClient();
    virtual ~CPersistencyClient();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();

private:
    int m_4[26];
};

class CPersistenceClient {
public:
    CPersistenceClient();
    virtual ~CPersistenceClient();
    virtual void slot2();

private:
    int m_4[3];
};

class CSmartTest {
public:
    CSmartTest();
    ~CSmartTest();

private:
    int m_0[6];
};

class CHddManager {
public:
    void registerClient(unsigned id, CHddMgrClient *client) __asm__("FUN_0852bd30");
    int requestInfo(CHddMgrClient *client, const int &kind) __asm__("FUN_0852be6c");
};

class CPersistencySystem {
public:
    void registerName(const CHBString &name) __asm__("FUN_08529688");
    void unregisterName(const CHBString &name) __asm__("FUN_085296cc");
};

class CPersistencePresCtrl {
public:
    void registerClient(unsigned id, CPersistenceClient *client) __asm__("FUN_087195f0");
};

CHddManager *findHddManager(const char *name) __asm__("FUN_0852bc30");
void releaseHddManager(const char *name) __asm__("FUN_0852bcb8");
CPersistencySystem *findPersistencySystem(const char *name) __asm__("FUN_0852954c");
void releasePersistencySystem(const char *name) __asm__("FUN_085295a8");
CPersistencePresCtrl *findPersistencePresCtrl(const char *name) __asm__("FUN_0871951c");
void releasePersistencePresCtrl(const char *name) __asm__("FUN_08719578");

class CPDiagHdd : public CHBObject,
                  public CSPDiagHddStub,
                  public CHBTimerListener,
                  public CErrorMemoryClient,
                  public CErrorMemoryApp,
                  public CHddMgrClient,
                  public CPersistencyClient,
                  public CPersistenceClient {
public:
    CPDiagHdd();
    virtual ~CPDiagHdd();
    virtual void request2();
    virtual void request3();
    virtual void request4();
    virtual void request5();
    virtual void request6();
    virtual void request7();
    virtual void request8();
    virtual void request9();
    virtual void request10();
    virtual void request11();
    virtual void request12();

private:
    CHBTimer *m_timer;
    CSmartTest m_smartTest;
    short m_448;
    short m_450;
    int m_452;
    int m_456;
    short m_460;
    CHddManager *m_hddManager;
    CPersistencySystem *m_persistencySystem;
    CPersistencePresCtrl *m_persistence;
    int m_476;
};

enum { DIAG_TIMER_INTERVAL = 2000, ERROR_HDD = 55, ERROR_HDD_MECHANICAL = 3 };

extern const CHBTraceInfo traceDiagHdd __asm__("d_09ce1edc");
extern const char sErrorMemory[] __asm__("s_095945f4");
extern const char sHddManager[] __asm__("s_0959446c");
extern const char sPersistencySystem[] __asm__("s_09594478");
extern const char sPersistence[] __asm__("s_0959448c");
extern const char sDiagHdd[] __asm__("s_095941a0");
extern const char sFile[] __asm__("s_09594090");

CPDiagHdd::CPDiagHdd()
    : CErrorMemoryClient(sErrorMemory), m_448(0), m_450(0), m_460(0), m_hddManager(findHddManager(sHddManager)),
      m_persistencySystem(findPersistencySystem(sPersistencySystem)), m_persistence(findPersistencePresCtrl(sPersistence)), m_476(0)
{
    CHBTrace trace(&traceDiagHdd);
    CIntList errors;
    if (m_hddManager == 0)
        hbAssertFailed(64, sFile);
    m_persistencySystem->registerName(CHBString(sDiagHdd));
    m_hddManager->registerClient(0x8000000f, this);
    m_persistence->registerClient(0x80000002, this);
    errors.append(ERROR_HDD);
    errors.append(ERROR_HDD_MECHANICAL);
    registerErrors(errors, CHBString(sDiagHdd));
    m_hddManager->requestInfo(this, 7);
    m_452 = 2;
    m_456 = 0;
    m_timer = new CHBTimer(this);
    m_timer->start(DIAG_TIMER_INTERVAL, -1);
}

CPDiagHdd::~CPDiagHdd()
{
    if (!m_timer) {
        hbAssertFailed(97, sFile);
    } else {
        m_timer->stop();
        delete m_timer;
        m_timer = 0;
    }
    unregisterErrors(CHBString(sDiagHdd));
    m_persistencySystem->unregisterName(CHBString(sDiagHdd));
    if (m_hddManager)
        releaseHddManager(sHddManager);
    releasePersistencySystem(sPersistencySystem);
    releasePersistencePresCtrl(sPersistence);
}
