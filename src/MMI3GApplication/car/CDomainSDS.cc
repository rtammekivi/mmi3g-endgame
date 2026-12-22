/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CDomainC2Ev=0x088de8a0 _ZN7CDomainD2Ev=0x088de804 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZTV10CDomainSDS=0x096af164 _ZN10CDomainSDSD1Ev=0x088e84e0 _ZN10CDomainSDSD0Ev=0x088e841c _ZN10CDomainSDSC1Ev=0x088e8588 _ZN12CEventClientC2Ev=0x0808581c _ZN12CEventClientD2Ev=0x080857fc _ZN8CHBTimerC1EP12CEventClient=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN12CTTSListenerC2Ev=0x087386a8 _ZN12CTTSListenerD2Ev=0x087386cc */
#include "CDomains.h"

extern const CHBTraceInfo tiGetInstance __asm__("d_09d02478");
extern const CHBTraceInfo tiConstruct __asm__("d_09d0246c");
extern const CHBTraceInfo tiProcessTimerEvent __asm__("d_09d02460");
extern const CHBTraceInfo tiProcessTTSEvent __asm__("d_09d02454");
extern const CHBTraceInfo tiSetNotification __asm__("d_09d02448");
extern const CHBTraceInfo tiDeleteThis __asm__("d_09d0243c");
extern const char sRegister[] __asm__("s_096af1d0");
extern const char sTimeout[] __asm__("s_096af1fc");
extern const char sSignal[] __asm__("s_096af264");
extern const char sTTSPresCtrl[] __asm__("s_096af2c4");
extern const char s_lock __asm__("d_09d02434");
extern CDomainSDS *s_instance __asm__("d_09a502f4");

CDomainSDS::CDomainSDS() : m_tts(0), m_registered(0), m_timer(0)
{
}

CDomainSDS::~CDomainSDS()
{
    m_registered = 0;
    m_timer->stop();
    delete m_timer;
    CTTSPresCtrl::release(sTTSPresCtrl);
    m_tts = 0;
    m_timer = 0;
}

CDomainSDS *CDomainSDS::getInstance()
{
    CHBTrace t(&tiGetInstance);
    CHBLockGuard guard(&s_lock);
    if (!s_instance) {
        s_instance = new CDomainSDS;
        hbAtExit(DeleteThis);
    }
    return s_instance;
}

void CDomainSDS::DeleteThis()
{
    CHBTrace t(&tiDeleteThis);
    delete s_instance;
}

int CDomainSDS::construct(SDomainOwner *newOwner, int newId)
{
    CHBTrace t(&tiConstruct);
    owner = newOwner;
    id = newId;
    ids.clear();
    ids.insert(0, 20);
    ids.insert(1, 14);
    packages.clear();
    packages.insert(20, 0);
    packages.insert(14, 0);
    CStarterHandler *starter = CStarterHandler::getInstance();
    starter->addListener(this, 20);
    starter->addListener(this, 14);
    m_tts = CTTSPresCtrl::getInstance(sTTSPresCtrl);
    m_timer = new CHBTimer(this);
    return 0;
}

void CDomainSDS::setNotification()
{
    CHBTrace t(&tiSetNotification);
    if (!m_registered) {
        t.info(sRegister);
        m_registered = 1;
        if (m_timer)
            m_timer->start(20000, 1);
        if (m_tts)
            m_tts->registerAttribute(0xc0000001, this);
    }
}

void CDomainSDS::processTTSEvent(const CSGEvent &event)
{
    CHBTrace t(&tiProcessTTSEvent);
    if (event.type == 514 && event.attribute == 0xc0000001 && m_tts->m_state == 2) {
        if (m_timer)
            m_timer->stop();
        t.info(sSignal);
        owner->domainRequester()->setSdsState(4);
    }
}

void CDomainSDS::processTimerEvent(const CSGEvent &event)
{
    CHBTrace t(&tiProcessTimerEvent);
    if (!m_timer)
        return;
    if (*event.timer == *m_timer) {
        m_timer->stop();
        t.info(sTimeout);
        owner->domainRequester()->setSdsState(4);
    }
}
