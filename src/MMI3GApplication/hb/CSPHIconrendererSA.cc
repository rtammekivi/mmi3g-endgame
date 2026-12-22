/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CDSIProxyC2EiiPKcS1_S1_P15CDSIFrameworkIf=0x086fdd74 _ZN24CSPHIconrendererSAClientC2Ev=0x0905f48c _ZN28CSPHIconrendererSAConnectionC2Ev=0x09052190 _ZN18CSPHIconrendererSAC1EiPKcP15CDSIFrameworkIf=0x090521b4 _ZTV18CSPHIconrendererSA=0x09985d20 */
#include "CHBTrace.h"

extern const CHBTraceInfo createTrace __asm__("d_09d7ddd0");
extern const char adapterName[] __asm__("s_09986540");
extern const char adapterVersion[] __asm__("s_09986534");
extern const char createdMessage[] __asm__("s_09986550");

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

class CSPHIconrendererSAClient {
public:
    CSPHIconrendererSAClient();
    virtual ~CSPHIconrendererSAClient();
    virtual void onMessage();

private:
    int m_4[3];
};

class CSPHIconrendererSAConnection {
public:
    CSPHIconrendererSAConnection();
    virtual ~CSPHIconrendererSAConnection();
    virtual void onEvent();

private:
    int m_4[3];
};

class IconrendererProxy;

class CSPHIconrendererSA : public CDSIProxy, public CSPHIconrendererSAClient, public CSPHIconrendererSAConnection {
public:
    CSPHIconrendererSA(int instance, const char *controller, CDSIFrameworkIf *framework);
    virtual ~CSPHIconrendererSA();

private:
    IconrendererProxy *m_proxy;
};

CSPHIconrendererSA::CSPHIconrendererSA(int instance, const char *controller, CDSIFrameworkIf *framework)
    : CDSIProxy(57, instance, adapterName, adapterVersion, controller, framework)
    , m_proxy(0)
{
    CHBTrace trace(&createTrace);
    trace.info(createdMessage, name());
}
