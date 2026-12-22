/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZTV28CPResourcePrioManagerDevImpl=0x095def64 _ZN28CPResourcePrioManagerDevImplC1Ei=0x08743fe4 _ZN12CMostDevImplC2Ev=0x08075388 _ZN18CMostEventListenerC2Ev=0x08c55ea4 _ZN20CMostControlListenerC2EPKc=0x08de6ba4 _ZN16CConnectionTableC1EPKci=0x09047204 _ZN14CSourceManagerC1ER17CConnectionEvents=0x0874abc4 _ZN14CPrioControlerC1ER19CConnectionRequestsi=0x087443c4 _ZN19CPAudi3GDiagnosticsC1EP15CDiagnosticsLog=0x08749d50 _ZN16CStaticBlockListC1Ev=0x087485ec _ZN17CGeneralLogDevSetC2ER19CPAudi3GDiagnosticsR16CStaticBlockList=0x08744704 _ZN12CPrioChannelC1EiPKc=0x0874394c _ZN12CServiceNameD1Ev=0x0808588c _ZN13CGSyncRoutingC1EPKcP17CGeneralLogDevSetRK12CServiceName=0x09038d14 _ZN15CSyncChannelSRMC1EP16CConnectionTableiiii=0x0874ad04 _ZN15CGSyncSourceSRMC1EP16CConnectionTableP13CGSyncRoutingiiiP15CDiagnosticsLogP19CPAudi3GDiagnosticsi=0x0874b2f8 _ZN10CGSyncSinkC1EP16CConnectionTableP13CGSyncRoutingiii=0x09037628 */
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo prioInfo __asm__("d_09cf6c78");
extern const char subsystemName[] __asm__("d_095df250");
extern const char resourceManagerName[] __asm__("d_095df2f8");
extern const char startingText[] __asm__("d_095df314");
extern const char serviceBroker[] __asm__("d_095df360");
extern const char noRoutingText[] __asm__("d_095df374");
extern const char sourceFile[] __asm__("d_095df058");
extern const int defaultChannels __asm__("d_095e0120");

class CDiagnosticsLog;
class CGSyncSourceSRM;

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
CDiagnosticsLog *openSubsystem(const char *name) __asm__("FUN_08de7b48");

class CServiceName {
public:
    CServiceName(const CServiceName &other);
    ~CServiceName();

private:
    int m_0[4];
};

class CSubsystemLog {
public:
    CSubsystemLog(const char *name) : m_24(openSubsystem(name)) {}

    int m_0[6];
    CDiagnosticsLog *m_24;
};

class CMostDevImpl {
public:
    CMostDevImpl();
    virtual ~CMostDevImpl();
    virtual void onEvent();

private:
    int m_4[4];
};

class CMostEventListener {
public:
    CMostEventListener();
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
    CMostControlListener(const char *name);
    void subscribe(int event, int mode) __asm__("FUN_08de6d8c");
    ~CMostControlListener();
};

class CConnectionEvents {
public:
    int m_0;
};

class CConnectionRequests {
public:
    int m_0;
};

class CConnectionTableRoot {
public:
    int m_0;
};

class CSourceManager;
class CPrioControler;

class CConnectionTable : public CConnectionTableRoot, public CConnectionEvents, public CConnectionRequests {
public:
    CConnectionTable(const char *name, int timeout);
    ~CConnectionTable();
    void setSourceManager(CSourceManager *manager) __asm__("FUN_090472e4");
    void setPrioControler(CPrioControler *controler) __asm__("FUN_0904664e");

private:
    int m_12[53];
};

class CSourceManager {
public:
    CSourceManager(CConnectionEvents &events);
    ~CSourceManager();

private:
    int m_0[9];
};

class CPrioControler {
public:
    CPrioControler(CConnectionRequests &requests, int attributes);
    ~CPrioControler();

private:
    int m_0[7];
};

class CPAudi3GDiagnostics {
public:
    CPAudi3GDiagnostics(CDiagnosticsLog *log);
    void setSyncSource(CGSyncSourceSRM *source) __asm__("FUN_08749bd4");
    ~CPAudi3GDiagnostics();

private:
    int m_0[39];
};

class CStaticBlockList {
public:
    CStaticBlockList();
    CServiceName serviceName() __asm__("FUN_08748b00");
    ~CStaticBlockList();

private:
    int m_0[18];
};

class CGeneralLogDevSet {
public:
    CGeneralLogDevSet(CPAudi3GDiagnostics &diagnostics, CStaticBlockList &blocks);
    ~CGeneralLogDevSet();

private:
    int m_0[3];
};

class CSyncClient {
public:
    int m_0;
};

class CSyncDevice {
public:
    int m_0[15];
};

class CGSyncRouting {
public:
    CGSyncRouting(const char *broker, CGeneralLogDevSet *devices, const CServiceName &name);
    void addClient(CSyncClient *client) __asm__("FUN_09038e0c");

private:
    int m_0[24];
};

class CSyncChannelSRM {
public:
    CSyncChannelSRM(CConnectionTable *table, int block, int instance, int first, int function);
    void setNumberOfChannels(int count) __asm__("FUN_0874aee4");

private:
    int m_0[17];
};

class CGSyncSourceSRM : public CSyncDevice, public CSyncClient {
public:
    CGSyncSourceSRM(CConnectionTable *table, CGSyncRouting *routing, int block, int instance, int first, CDiagnosticsLog *log, CPAudi3GDiagnostics *diagnostics, int count);

private:
    int m_64[23];
};

class CGSyncSink : public CSyncDevice, public CSyncClient {
public:
    CGSyncSink(CConnectionTable *table, CGSyncRouting *routing, int block, int instance, int first);

private:
    int m_64[8];
};

class CLogDevProxies : public CGeneralLogDevSet {
public:
    CLogDevProxies(CPAudi3GDiagnostics &diagnostics, CStaticBlockList &blocks)
        : CGeneralLogDevSet(diagnostics, blocks), m_12(0), m_16(0), m_20(0), m_24(0), m_28(0)
    {
    }

    CGSyncRouting *m_12;
    CSyncChannelSRM *m_16;
    CSyncChannelSRM *m_20;
    CGSyncSourceSRM *m_24;
    CGSyncSink *m_28;
};

class CPrioChannel {
public:
    CPrioChannel(int handle, const char *name);
    ~CPrioChannel();

private:
    int m_0[7];
};

class CPResourcePrioManagerDevImpl : public CMostDevImpl, public CMostEventListener, public CMostControlListener {
public:
    CPResourcePrioManagerDevImpl(int attributes);
    virtual ~CPResourcePrioManagerDevImpl();
    void operator delete(void *object) __asm__("FUN_0807e414");

private:
    int channelHandle() __asm__("FUN_08743ae4");

    CConnectionTable m_156;
    CSourceManager m_380;
    CPrioControler m_416;
    CSubsystemLog m_444;
    CPAudi3GDiagnostics m_472;
    CStaticBlockList m_628;
    CLogDevProxies m_700;
    CPrioChannel m_732;
};

CPResourcePrioManagerDevImpl::CPResourcePrioManagerDevImpl(int attributes)
    : CMostControlListener(subsystemName),
      m_156(resourceManagerName, 4000),
      m_380(m_156),
      m_416(m_156, attributes),
      m_444(subsystemName),
      m_472(m_444.m_24),
      m_700(m_472, m_628),
      m_732(channelHandle(), subsystemName)
{
    CHBTrace trace(&prioInfo);
    trace.info(startingText);
    subscribe(0xc0000000, 1);
    {
        CServiceName name = m_628.serviceName();
        m_700.m_12 = new CGSyncRouting(serviceBroker, &m_700, name);
    }
    m_156.setSourceManager(&m_380);
    m_156.setPrioControler(&m_416);
    if (m_444.m_24 && m_700.m_12) {
        m_700.m_16 = new CSyncChannelSRM(&m_156, 1, 0, 0, 0x8004);
        m_700.m_20 = new CSyncChannelSRM(&m_156, 1, 0, 1, 0x8001);
        m_700.m_24 = new CGSyncSourceSRM(&m_156, m_700.m_12, 1, 0, 0, m_444.m_24, &m_472, 64);
        m_700.m_28 = new CGSyncSink(&m_156, m_700.m_12, 1, 0, 0);
        m_472.setSyncSource(m_700.m_24);
        m_700.m_12->addClient(m_700.m_28);
        m_700.m_12->addClient(m_700.m_24);
        m_700.m_16->setNumberOfChannels((unsigned char)defaultChannels);
        m_700.m_20->setNumberOfChannels(0);
    } else {
        hbAssertFailed(133, sourceFile);
        trace.error(noRoutingText);
    }
}
