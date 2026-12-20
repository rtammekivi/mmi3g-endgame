/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CCarPresCtrl00C2Ev=0x08075388 _ZN14CCarPresCtrl00D2Ev=0x080753b4 _ZN19CCarKombiPresCtrl20C2Ev=0x09155c00 _ZN19CCarKombiPresCtrl20D2Ev=0x09155d34 _ZN23CSPHPersistenceListenerC2Ev=0x0871a370 _ZN23CSPHPersistenceListenerD2Ev=0x0871a394 _ZN19CCarKombiBAPHandlerC1EP19CCarKombiPresCtrl20=0x08864784 _ZN20CCarKombiCDEFHandlerC1EP19CCarKombiPresCtrl20=0x0886049c _ZTV17CCarKombiPresCtrl=0x09671da4 _ZN17CCarKombiPresCtrlC1Ev=0x0885c7e4 _ZN17CCarKombiPresCtrlD1Ev=0x0885c928 _ZN17CCarKombiPresCtrlD0Ev=0x0885c9f0 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#pragma interface
#include "CHBTrace.h"

void *operator new(unsigned int size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceKombiPresCtrl __asm__("d_09cfe440");
extern const char sKombiPresCtrlFile[] __asm__("s_09671f10");
extern const char sPersistenceProxyNull[] __asm__("s_09671ef0");
extern const char sPersistencePresCtrl[] __asm__("s_09671edc");

class CCarPresCtrl00 {
public:
    CCarPresCtrl00();
    virtual ~CCarPresCtrl00();
    char m_pad4[16];
};

class CCarKombiPresCtrl20 {
public:
    CCarKombiPresCtrl20();
    virtual ~CCarKombiPresCtrl20();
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
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    char m_pad4[0x228];
};

class CSPHPersistenceListener {
public:
    CSPHPersistenceListener();
    virtual ~CSPHPersistenceListener();
    char m_pad4[12];
};

class CSPHPersistenceProxy {
public:
    static CSPHPersistenceProxy *get(const char *name) __asm__("FUN_0871951c");
    static void release(const char *name) __asm__("FUN_08719578");
    void addListener(int mask, CSPHPersistenceListener *listener) __asm__("FUN_087195f0");
    void removeListener(CSPHPersistenceListener *listener) __asm__("FUN_08719618");
};

class CCarKombiBAPHandler {
public:
    CCarKombiBAPHandler(CCarKombiPresCtrl20 *owner);
    virtual ~CCarKombiBAPHandler();
    char m_pad4[88];
};

class CCarKombiCDEFHandler {
public:
    CCarKombiCDEFHandler(CCarKombiPresCtrl20 *owner);
    virtual ~CCarKombiCDEFHandler();
    char m_pad4[56];
};

class CCarKombiPresCtrl : public CCarPresCtrl00, public CCarKombiPresCtrl20, public CSPHPersistenceListener {
public:
    CCarKombiPresCtrl();
    virtual ~CCarKombiPresCtrl();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual void u5();
    virtual void u6();
    virtual void u7();
    virtual void u8();
    virtual void u9();
    virtual void u10();
    virtual void u11();
    virtual void u12();
    virtual void u13();
    virtual void u14();
    virtual void u15();
    virtual void u16();
    virtual void u17();
    virtual void u18();
    virtual void u19();
    virtual void u20();
    virtual void u21();

    CCarKombiBAPHandler *m_bap;
    CCarKombiCDEFHandler *m_cdef;
    CSPHPersistenceProxy *m_persistence;
};

CCarKombiPresCtrl::CCarKombiPresCtrl()
    : m_bap(0), m_cdef(0), m_persistence(CSPHPersistenceProxy::get(sPersistencePresCtrl))
{
    CHBTrace trace(&traceKombiPresCtrl);
    m_bap = new CCarKombiBAPHandler(this);
    m_cdef = new CCarKombiCDEFHandler(this);
    if (m_persistence == 0)
        trace.error(sPersistenceProxyNull);
    else
        m_persistence->addListener(0x80000001, this);
    if (m_bap == 0)
        hbAssertFailed(72, sKombiPresCtrlFile);
    if (m_cdef == 0)
        hbAssertFailed(73, sKombiPresCtrlFile);
}

CCarKombiPresCtrl::~CCarKombiPresCtrl()
{
    delete m_bap;
    m_bap = 0;
    delete m_cdef;
    m_cdef = 0;
    if (m_persistence) {
        m_persistence->removeListener(this);
        CSPHPersistenceProxy::release(sPersistencePresCtrl);
    }
}
