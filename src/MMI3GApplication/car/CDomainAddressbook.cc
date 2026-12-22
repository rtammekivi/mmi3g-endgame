/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CDomainC2Ev=0x088de8a0 _ZN7CDomainD2Ev=0x088de804 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZTV18CDomainAddressbook=0x096afccc _ZN18CDomainAddressbookD1Ev=0x088ea434 _ZN18CDomainAddressbookD0Ev=0x088ea3a8 _ZN18CDomainAddressbookC1Ev=0x088ea4b0 _ZN12CEventClientC2Ev=0x0808581c _ZN12CEventClientD2Ev=0x080857fc _ZN8CHBTimerC1EP12CEventClient=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 */
#include "CDomains.h"

extern const CHBTraceInfo tiGetInstance __asm__("d_09d025d8");
extern const CHBTraceInfo tiConstruct __asm__("d_09d025cc");
extern const CHBTraceInfo tiProcessTimerEvent __asm__("d_09d025c0");
extern const CHBTraceInfo tiSetNotification __asm__("d_09d025b4");
extern const CHBTraceInfo tiDeleteThis __asm__("d_09d025a8");
extern const char sRegister[] __asm__("s_096afd28");
extern const char sSignal[] __asm__("s_096afd5c");
extern const char s_lock __asm__("d_09d025a0");
extern CDomainAddressbook *s_instance __asm__("d_09a50308");

CDomainAddressbook::CDomainAddressbook() : m_registered(0), m_timer(0)
{
}

CDomainAddressbook::~CDomainAddressbook()
{
    m_registered = 0;
    m_timer->stop();
    delete m_timer;
    m_timer = 0;
}

CDomainAddressbook *CDomainAddressbook::getInstance()
{
    CHBTrace t(&tiGetInstance);
    CHBLockGuard guard(&s_lock);
    if (!s_instance) {
        s_instance = new CDomainAddressbook;
        hbAtExit(DeleteThis);
    }
    return s_instance;
}

void CDomainAddressbook::DeleteThis()
{
    CHBTrace t(&tiDeleteThis);
    delete s_instance;
}

int CDomainAddressbook::construct(SDomainOwner *newOwner, int newId)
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

void CDomainAddressbook::setNotification()
{
    CHBTrace t(&tiSetNotification);
    if (!m_registered) {
        t.info(sRegister);
        m_registered = 1;
        if (m_timer)
            m_timer->start(2000, 1);
    }
}

void CDomainAddressbook::processTimerEvent(const CSGEvent &event)
{
    CHBTrace t(&tiProcessTimerEvent);
    if (!m_timer)
        return;
    if (*event.timer == *m_timer) {
        m_timer->stop();
        t.info(sSignal);
        owner->domainRequester()->setAddressbookState(4);
    }
}
