/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CDSIProxyC2EiiPKcS1_S1_P15CDSIFrameworkIf=0x086fdd74 _ZN21CSPHMapViewerSAClientC2Ev=0x09066934 _ZN25CSPHMapViewerSAConnectionC2Ev=0x09058148 _ZN15CSPHMapViewerSAC1EiPKcP15CDSIFrameworkIf=0x0905816c _ZTV15CSPHMapViewerSA=0x099868c0 */
#include "CHBTrace.h"

extern const CHBTraceInfo createTrace __asm__("d_09d7de70");
extern const char adapterName[] __asm__("s_09989520");
extern const char adapterVersion[] __asm__("s_09989510");
extern const char createdMessage[] __asm__("s_09989530");

class CDSIFrameworkIf;

class CDSIServiceListener {
public:
    virtual ~CDSIServiceListener();
    virtual void onServiceEvent();
};

class CDSIServiceBase {
public:
    virtual ~CDSIServiceBase();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
};

class CDSIProxy : public CDSIServiceBase, public CDSIServiceListener {
public:
    CDSIProxy(int kind, int instance, const char *name, const char *version, const char *controller, CDSIFrameworkIf *framework);
    virtual ~CDSIProxy();
    const char *name() __asm__("FUN_086fcfd8");

private:
    char m_8[140];
};

class CSPHMapViewerSAClient {
public:
    CSPHMapViewerSAClient();
    virtual ~CSPHMapViewerSAClient();
    virtual void onMessage();

private:
    int m_4[3];
};

class CSPHMapViewerSAConnection {
public:
    CSPHMapViewerSAConnection();
    virtual ~CSPHMapViewerSAConnection();
    virtual void onEvent();

private:
    int m_4[3];
};

class MapViewerProxy;

class CSPHMapViewerSA : public CDSIProxy, public CSPHMapViewerSAClient, public CSPHMapViewerSAConnection {
public:
    CSPHMapViewerSA(int instance, const char *controller, CDSIFrameworkIf *framework);
    virtual ~CSPHMapViewerSA();

private:
    MapViewerProxy *m_proxy;
};

CSPHMapViewerSA::CSPHMapViewerSA(int instance, const char *controller, CDSIFrameworkIf *framework)
    : CDSIProxy(17, instance, adapterName, adapterVersion, controller, framework)
    , m_proxy(0)
{
    CHBTrace trace(&createTrace);
    trace.info(createdMessage, name());
}
