/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CCarPresCtrl00C2Ev=0x08075388 _ZN14CCarPresCtrl00D2Ev=0x080753b4 _ZN21CCarComfortPresCtrl20C2Ev=0x0914c18c _ZN21CCarComfortPresCtrl20D2Ev=0x0914c2e8 _ZN23CSPHPersistenceListenerC2Ev=0x0871a370 _ZN23CSPHPersistenceListenerD2Ev=0x0871a394 _ZN21CCarComfortBAPHandlerC1EP21CCarComfortPresCtrl20=0x08856bbc _ZN22CCarComfortCDEFHandlerC1EP21CCarComfortPresCtrl20=0x088529f8 _ZTV19CCarComfortPresCtrl=0x0966aea0 _ZN19CCarComfortPresCtrlC1Ev=0x0884dd80 _ZN19CCarComfortPresCtrlD1Ev=0x0884dec0 _ZN19CCarComfortPresCtrlD0Ev=0x0884df88 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#pragma interface
#include "CHBTrace.h"

void *operator new(unsigned int size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceComfortPresCtrl __asm__("d_09cfdd38");
extern const char sComfortPresCtrlFile[] __asm__("s_0966b074");
extern const char sPersistenceProxyNull[] __asm__("s_0966b08c");
extern const char sPersistencePresCtrl[] __asm__("s_0966b060");

class CCarPresCtrl00 {
public:
    CCarPresCtrl00();
    virtual ~CCarPresCtrl00();
    char m_pad4[16];
};

class CCarComfortPresCtrl20 {
public:
    CCarComfortPresCtrl20();
    virtual ~CCarComfortPresCtrl20();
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
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    char m_pad4[0x2a0];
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

class CCarComfortBAPHandler {
public:
    CCarComfortBAPHandler(CCarComfortPresCtrl20 *owner);
    virtual ~CCarComfortBAPHandler();
    char m_pad4[100];
};

class CCarComfortCDEFHandler {
public:
    CCarComfortCDEFHandler(CCarComfortPresCtrl20 *owner);
    virtual ~CCarComfortCDEFHandler();
    char m_pad4[136];
};

class CCarComfortPresCtrl : public CCarPresCtrl00, public CCarComfortPresCtrl20, public CSPHPersistenceListener {
public:
    CCarComfortPresCtrl();
    virtual ~CCarComfortPresCtrl();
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
    virtual void u22();
    virtual void u23();
    virtual void u24();
    virtual void u25();
    virtual void u26();
    virtual void u27();
    virtual void u28();

    CCarComfortBAPHandler *m_bap;
    CCarComfortCDEFHandler *m_cdef;
    CSPHPersistenceProxy *m_persistence;
};

CCarComfortPresCtrl::CCarComfortPresCtrl()
    : m_bap(0), m_cdef(0), m_persistence(CSPHPersistenceProxy::get(sPersistencePresCtrl))
{
    CHBTrace trace(&traceComfortPresCtrl);
    m_bap = new CCarComfortBAPHandler(this);
    m_cdef = new CCarComfortCDEFHandler(this);
    if (m_bap == 0)
        hbAssertFailed(80, sComfortPresCtrlFile);
    if (m_cdef == 0)
        hbAssertFailed(81, sComfortPresCtrlFile);
    if (m_persistence == 0)
        trace.error(sPersistenceProxyNull);
    else
        m_persistence->addListener(0x80000001, this);
}

CCarComfortPresCtrl::~CCarComfortPresCtrl()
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
