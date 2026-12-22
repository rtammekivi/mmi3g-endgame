/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CDomainC2Ev=0x088de8a0 _ZN7CDomainD2Ev=0x088de804 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZTV11CDomainInfo=0x096af5cc _ZN11CDomainInfoD1Ev=0x088e9030 _ZN11CDomainInfoD0Ev=0x088e8fa4 _ZN11CDomainInfoC1Ev=0x088e90ac _ZN12CEventClientC2Ev=0x0808581c _ZN12CEventClientD2Ev=0x080857fc _ZN8CHBTimerC1EP12CEventClient=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 */
#include "CDomains.h"

extern const CHBTraceInfo tiGetInstance __asm__("d_09d02500");
extern const CHBTraceInfo tiConstruct __asm__("d_09d024f4");
extern const CHBTraceInfo tiProcessTimerEvent __asm__("d_09d024e8");
extern const CHBTraceInfo tiSetNotification __asm__("d_09d024dc");
extern const CHBTraceInfo tiDeleteThis __asm__("d_09d024d0");
extern const char sRegister[] __asm__("s_096af620");
extern const char sSignal[] __asm__("s_096af650");
extern const char s_lock __asm__("d_09d024c8");
extern CDomainInfo *s_instance __asm__("d_09a502fc");

CDomainInfo::CDomainInfo() : m_registered(0), m_timer(0)
{
}

CDomainInfo::~CDomainInfo()
{
    m_registered = 0;
    m_timer->stop();
    delete m_timer;
    m_timer = 0;
}

CDomainInfo *CDomainInfo::getInstance()
{
    CHBTrace t(&tiGetInstance);
    CHBLockGuard guard(&s_lock);
    if (!s_instance) {
        s_instance = new CDomainInfo;
        hbAtExit(DeleteThis);
    }
    return s_instance;
}

void CDomainInfo::DeleteThis()
{
    CHBTrace t(&tiDeleteThis);
    delete s_instance;
}

int CDomainInfo::construct(SDomainOwner *newOwner, int newId)
{
    CHBTrace t(&tiConstruct);
    owner = newOwner;
    id = newId;
    ids.clear();
    ids.insert(0, 20);
    packages.clear();
    packages.insert(20, 0);
    CStarterHandler *starter = CStarterHandler::getInstance();
    starter->addListener(this, 20);
    m_timer = new CHBTimer(this);
    return 0;
}

void CDomainInfo::setNotification()
{
    CHBTrace t(&tiSetNotification);
    if (!m_registered) {
        t.info(sRegister);
        m_registered = 1;
        if (m_timer)
            m_timer->start(1500, 1);
    }
}

void CDomainInfo::processTimerEvent(const CSGEvent &event)
{
    CHBTrace t(&tiProcessTimerEvent);
    if (!m_timer)
        return;
    if (*event.timer == *m_timer) {
        m_timer->stop();
        t.info(sSignal);
        owner->domainRequester()->setInfoState(4);
    }
}
