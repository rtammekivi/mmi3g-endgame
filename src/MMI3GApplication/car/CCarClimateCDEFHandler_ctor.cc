/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CCarBAPHandlerBaseC2EPv=0x0884dca4 _ZN18CCarBAPHandlerBaseD2Ev=0x0884dc80 _ZN17CCarHandlerBase44C2Ev=0x0915884c _ZN17CCarHandlerBase44D2Ev=0x09158870 _ZN23CSPHPersistenceListenerC2Ev=0x0871a370 _ZN23CSPHPersistenceListenerD2Ev=0x0871a394 _ZTV22CCarClimateCDEFHandler=0x096676bc _ZN22CCarClimateCDEFHandlerC1EPv=0x088470c8 _ZN22CCarClimateCDEFHandlerD0Ev=0x08846684 _ZN22CCarClimateCDEFHandlerD1Ev=0x08846848 _ZdlPv=0x0807e414 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceClimateCDEFHandler __asm__("d_09cfda20");
extern const char sClimateCDEFUsed[] __asm__("s_096687dc");
extern const char sPersistenceProxyNull[] __asm__("s_09668818");
extern const char sCarKombiProxyNull[] __asm__("s_09668838");
extern const char sPersistencePresCtrl[] __asm__("s_09668664");
extern const char sCarKombiPresCtrl[] __asm__("s_09668678");

class CCarBAPHandlerBase {
public:
    CCarBAPHandlerBase(void *owner);
    virtual ~CCarBAPHandlerBase();
    char m_pad4[16];
};

class CCarHandlerBase44 {
public:
    CCarHandlerBase44();
    virtual ~CCarHandlerBase44();
    virtual void w2();
    char m_pad4[12];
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

class CCarKombiPresCtrlProxy {
public:
    static CCarKombiPresCtrlProxy *get(const char *name) __asm__("FUN_09157918");
    static void release(const char *name) __asm__("FUN_09157944");
    void addListener(unsigned int id, CCarHandlerBase44 *listener) __asm__("FUN_091579a4");
    void removeListener(CCarHandlerBase44 *listener) __asm__("FUN_091579cc");
};

class CCarRecord {
public:
    void addListener(CCarBAPHandlerBase *listener) __asm__("FUN_08c6dc20");
    void removeListener(CCarBAPHandlerBase *listener) __asm__("FUN_08c6e32c");
};

class CCarClimateModel {
public:
    CCarRecord *record0() __asm__("FUN_091f3608");
    CCarRecord *record1() __asm__("FUN_091f361a");
    CCarRecord *record2() __asm__("FUN_091f362e");
    CCarRecord *record3() __asm__("FUN_091f3642");
    CCarRecord *record4() __asm__("FUN_091f3656");
    CCarRecord *record5() __asm__("FUN_091f366a");
    CCarRecord *record6() __asm__("FUN_091f367e");
    CCarRecord *record7() __asm__("FUN_091f3692");
    CCarRecord *record8() __asm__("FUN_091f36a6");
    CCarRecord *record9() __asm__("FUN_091f36ba");
    CCarRecord *record10() __asm__("FUN_091f36ce");
    CCarRecord *record11() __asm__("FUN_091f36e2");
    CCarRecord *record12() __asm__("FUN_091f36f6");
    CCarRecord *record13() __asm__("FUN_091f370a");
    void removeClient(CCarBAPHandlerBase *client) __asm__("FUN_08c6f068");
};

CCarClimateModel *createClimateModel(int kind, void *client, int flags) __asm__("FUN_087ea540");

class CCarClimateCDEFHandler : public CCarBAPHandlerBase, public CCarHandlerBase44, public CSPHPersistenceListener {
public:
    CCarClimateCDEFHandler(void *owner);
    virtual ~CCarClimateCDEFHandler();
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
    virtual void u29();
    virtual void u30();
    virtual void u31();
    virtual void u32();
    virtual void u33();
    virtual void u34();
    virtual void u35();
    virtual void u36();
    virtual void u37();
    virtual void u38();
    virtual void u39();
    virtual void u40();
    virtual void u41();
    virtual void u42();
    virtual void u43();
    virtual void u44();
    virtual void u45();
    virtual void u46();
    virtual void u47();
    void removeAllListeners() __asm__("FUN_08846448");

    CCarClimateModel *m_model;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    CCarKombiPresCtrlProxy *m_kombi;
    CSPHPersistenceProxy *m_persistence;
};

CCarClimateCDEFHandler::CCarClimateCDEFHandler(void *owner)
    : CCarBAPHandlerBase(owner), m_model(createClimateModel(1, this, 0)), m_56(0), m_60(0), m_64(0), m_68(0),
      m_72(0), m_76(0), m_80(0), m_84(0), m_88(0), m_92(0), m_96(0), m_100(0), m_104(0), m_108(0), m_112(0),
      m_116(0), m_120(0), m_kombi(CCarKombiPresCtrlProxy::get(sCarKombiPresCtrl)),
      m_persistence(CSPHPersistenceProxy::get(sPersistencePresCtrl))
{
    CHBTrace trace(&traceClimateCDEFHandler);
    trace.info(sClimateCDEFUsed);
    m_model->record0()->addListener(this);
    m_model->record1()->addListener(this);
    m_model->record2()->addListener(this);
    m_model->record3()->addListener(this);
    m_model->record4()->addListener(this);
    m_model->record5()->addListener(this);
    m_model->record6()->addListener(this);
    m_model->record7()->addListener(this);
    m_model->record8()->addListener(this);
    m_model->record9()->addListener(this);
    m_model->record10()->addListener(this);
    m_model->record11()->addListener(this);
    m_model->record12()->addListener(this);
    m_model->record13()->addListener(this);
    if (m_persistence == 0)
        trace.error(sPersistenceProxyNull);
    else
        m_persistence->addListener(0x80000001, this);
    if (m_kombi) {
        m_kombi->addListener(0xc0000007, this);
        m_kombi->addListener(0xc0000002, this);
    } else {
        trace.error(sCarKombiProxyNull);
    }
}

CCarClimateCDEFHandler::~CCarClimateCDEFHandler()
{
    m_model->record0()->removeListener(this);
    m_model->record1()->removeListener(this);
    m_model->record2()->removeListener(this);
    m_model->record3()->removeListener(this);
    m_model->record4()->removeListener(this);
    m_model->record5()->removeListener(this);
    m_model->record6()->removeListener(this);
    m_model->record7()->removeListener(this);
    m_model->record8()->removeListener(this);
    m_model->record9()->removeListener(this);
    m_model->record10()->removeListener(this);
    m_model->record11()->removeListener(this);
    m_model->record12()->removeListener(this);
    m_model->record13()->removeListener(this);
    removeAllListeners();
    m_model->removeClient(this);
    if (m_persistence) {
        m_persistence->removeListener(this);
        CSPHPersistenceProxy::release(sPersistencePresCtrl);
    }
    if (m_kombi) {
        m_kombi->removeListener(this);
        CCarKombiPresCtrlProxy::release(sCarKombiPresCtrl);
    }
}
