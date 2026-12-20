/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN15CCarHandlerBaseD2Ev=0x088578a8 _ZN17CCarHandlerBase44D2Ev=0x09158870 _ZN15CCarHandlerBaseC2EPv=0x088578e4 _ZN17CCarHandlerBase44C2Ev=0x0915884c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22CCarComfortCDEFHandlerC1EPv=0x088529f8 _ZTV22CCarComfortCDEFHandler=0x0966c018 _ZN22CCarComfortCDEFHandlerD0Ev=0x08852538 _ZN22CCarComfortCDEFHandlerD1Ev=0x088526c4 _ZdlPv=0x0807e414 */
#pragma interface
#include "CCarHandlerBase.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceComfortCDEFHandler __asm__("d_09cfdedc");
extern const char sCarKombiProxyNull[] __asm__("s_0966c954");
extern int seatPosTime __asm__("d_09a3baf8");
int seatPosTicks() __asm__("FUN_080807ac");

class CCarHandlerBase44 {
public:
    CCarHandlerBase44();
    virtual ~CCarHandlerBase44();
    char m_pad4[12];
};

class CCarKombiPresCtrlProxy {
public:
    static CCarKombiPresCtrlProxy *get(const char *name) __asm__("FUN_09157918");
    static void release(const char *name) __asm__("FUN_09157944");
    void addListener(unsigned int id, CCarHandlerBase44 *listener) __asm__("FUN_091579a4");
    void removeListener(CCarHandlerBase44 *listener) __asm__("FUN_091579cc");
};

extern const char sCarKombiPresCtrl[] __asm__("s_0966c830");

class CCarRecord {
public:
    void removeAllListeners() __asm__("FUN_08c5d4d0");
    void addListener(CCarHandlerBase *listener) __asm__("FUN_08c6dc20");
    void removeListener(CCarHandlerBase *listener) __asm__("FUN_08c6e32c");
};

class CCarComfortModel {
public:
    CCarRecord *istZuSollReifenDruck() __asm__("FUN_091f3782");
    CCarRecord *rdkStatus() __asm__("FUN_091f3796");
    CCarRecord *rdkIstDruck() __asm__("FUN_091f37aa");
    CCarRecord *rdkSollDruck() __asm__("FUN_091f37be");
    CCarRecord *rdkReifenTemperatur() __asm__("FUN_091f37d2");
    CCarRecord *wischen() __asm__("FUN_091f38ae");
    CCarRecord *zentralVerriegelung() __asm__("FUN_091f38c2");
    CCarRecord *zentralVerriegelungSetup() __asm__("FUN_091f38d6");
    CCarRecord *heckRollo() __asm__("FUN_091f38ea");
    CCarRecord *funkSchluesselMemory() __asm__("FUN_091f39da");
    CCarRecord *frontSitze() __asm__("FUN_091f39ee");
    CCarRecord *fondSitze() __asm__("FUN_091f3a02");
    CCarRecord *sitzSonderPosition() __asm__("FUN_091f3a16");
    CCarRecord *sitzMemoryCodierung() __asm__("FUN_091f3a2a");
    void removeClient(CCarHandlerBase *client) __asm__("FUN_08c6f068");
};

CCarComfortModel *createComfortModel(int kind, void *client, int flags) __asm__("FUN_087ea540");

class CCarComfortCDEFHandler : public CCarHandlerBase, public CCarHandlerBase44 {
public:
    CCarComfortCDEFHandler(void *owner);
    virtual ~CCarComfortCDEFHandler();
    virtual void n35();
    virtual void n36();
    virtual void n37();
    void removeAllListeners() __asm__("FUN_0885243c");

    CCarComfortModel *m_model;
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
    CCarKombiPresCtrlProxy *m_kombi;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
};

CCarComfortCDEFHandler::CCarComfortCDEFHandler(void *owner)
    : CCarHandlerBase(owner), m_model(createComfortModel(1, this, 0)), m_64(0), m_68(0), m_72(0), m_76(0), m_80(0),
      m_84(0), m_88(0), m_92(0), m_96(0), m_100(0), m_104(0), m_108(0), m_112(0), m_116(0),
      m_kombi(CCarKombiPresCtrlProxy::get(sCarKombiPresCtrl)), m_124(0), m_128(0), m_132(0), m_136(0)
{
    CHBTrace trace(&traceComfortCDEFHandler);
    m_model->istZuSollReifenDruck()->addListener(this);
    m_model->rdkStatus()->addListener(this);
    m_model->rdkIstDruck()->addListener(this);
    m_model->rdkSollDruck()->addListener(this);
    m_model->rdkReifenTemperatur()->addListener(this);
    m_model->wischen()->addListener(this);
    m_model->zentralVerriegelung()->addListener(this);
    m_model->zentralVerriegelungSetup()->addListener(this);
    m_model->heckRollo()->addListener(this);
    m_model->funkSchluesselMemory()->addListener(this);
    m_model->frontSitze()->addListener(this);
    m_model->fondSitze()->addListener(this);
    m_model->sitzSonderPosition()->addListener(this);
    m_model->sitzMemoryCodierung()->addListener(this);
    if (m_kombi) {
        m_kombi->addListener(0xc0000007, this);
        m_kombi->addListener(0xc000000c, this);
    } else {
        trace.error(sCarKombiProxyNull);
    }
    seatPosTime = seatPosTicks();
}

void CCarComfortCDEFHandler::removeAllListeners()
{
    m_model->istZuSollReifenDruck()->removeAllListeners();
    m_model->rdkStatus()->removeAllListeners();
    m_model->rdkIstDruck()->removeAllListeners();
    m_model->rdkSollDruck()->removeAllListeners();
    m_model->rdkReifenTemperatur()->removeAllListeners();
    m_model->wischen()->removeAllListeners();
    m_model->zentralVerriegelung()->removeAllListeners();
    m_model->zentralVerriegelungSetup()->removeAllListeners();
    m_model->heckRollo()->removeAllListeners();
    m_model->funkSchluesselMemory()->removeAllListeners();
    m_model->frontSitze()->removeAllListeners();
    m_model->fondSitze()->removeAllListeners();
    m_model->sitzSonderPosition()->removeAllListeners();
    m_model->sitzMemoryCodierung()->removeAllListeners();
}

CCarComfortCDEFHandler::~CCarComfortCDEFHandler()
{
    m_model->istZuSollReifenDruck()->removeListener(this);
    m_model->rdkStatus()->removeListener(this);
    m_model->rdkIstDruck()->removeListener(this);
    m_model->rdkSollDruck()->removeListener(this);
    m_model->rdkReifenTemperatur()->removeListener(this);
    m_model->wischen()->removeListener(this);
    m_model->zentralVerriegelung()->removeListener(this);
    m_model->zentralVerriegelungSetup()->removeListener(this);
    m_model->heckRollo()->removeListener(this);
    m_model->funkSchluesselMemory()->removeListener(this);
    m_model->frontSitze()->removeListener(this);
    m_model->fondSitze()->removeListener(this);
    m_model->sitzSonderPosition()->removeListener(this);
    m_model->sitzMemoryCodierung()->removeListener(this);
    removeAllListeners();
    m_model->removeClient(this);
    if (m_kombi) {
        m_kombi->removeListener(this);
        CCarKombiPresCtrlProxy::release(sCarKombiPresCtrl);
    }
}
