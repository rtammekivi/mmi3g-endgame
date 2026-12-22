/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CDomainC2Ev=0x088de8a0 _ZN7CDomainD2Ev=0x088de804 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZTV12CDomainPhone=0x096afad4 _ZN12CDomainPhoneD1Ev=0x088e9d7c _ZN12CDomainPhoneD0Ev=0x088e9ce0 _ZN12CDomainPhoneC1Ev=0x088e9e08 _ZN12CEventClientC2Ev=0x0808581c _ZN12CEventClientD2Ev=0x080857fc _ZN8CHBTimerC1EP12CEventClient=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 */
#include "CDomains.h"

extern const CHBTraceInfo tiGetInstance __asm__("d_09d02594");
extern const CHBTraceInfo tiConstruct __asm__("d_09d02588");
extern const CHBTraceInfo tiProcessTimerEvent __asm__("d_09d0257c");
extern const CHBTraceInfo tiSetNotification __asm__("d_09d02570");
extern const CHBTraceInfo tiDeleteThis __asm__("d_09d02564");
extern const char sRegister[] __asm__("s_096afb2c");
extern const char sSignal[] __asm__("s_096afb5c");
extern const char sTelephonyPresCtrl[] __asm__("s_096afbc0");
extern const char s_lock __asm__("d_09d0255c");
extern CDomainPhone *s_instance __asm__("d_09a50304");

CDomainPhone::CDomainPhone() : m_registered(0), m_telephony(0), m_timer(0)
{
}

CDomainPhone::~CDomainPhone()
{
    m_registered = 0;
    CTelephonyPresCtrl::release(sTelephonyPresCtrl);
    m_telephony = 0;
    m_timer->stop();
    delete m_timer;
    m_timer = 0;
}

CDomainPhone *CDomainPhone::getInstance()
{
    CHBTrace t(&tiGetInstance);
    CHBLockGuard guard(&s_lock);
    if (!s_instance) {
        s_instance = new CDomainPhone;
        hbAtExit(DeleteThis);
    }
    return s_instance;
}

void CDomainPhone::DeleteThis()
{
    CHBTrace t(&tiDeleteThis);
    CTelephonyPresCtrl *telephony = getInstance()->m_telephony;
    SDomainOwner *owner = getInstance()->owner;
    telephony->unregisterAttribute(0xc0000000, owner ? &owner->phoneListener : 0);
    delete s_instance;
}

int CDomainPhone::construct(SDomainOwner *newOwner, int newId)
{
    CHBTrace t(&tiConstruct);
    owner = newOwner;
    id = newId;
    ids.clear();
    ids.insert(0, 20);
    ids.insert(1, 1);
    ids.insert(2, 15);
    ids.insert(3, 13);
    ids.insert(4, 14);
    packages.clear();
    packages.insert(20, 0);
    packages.insert(1, 0);
    packages.insert(15, 0);
    packages.insert(13, 0);
    packages.insert(14, 0);
    CStarterHandler *starter = CStarterHandler::getInstance();
    starter->addListener(this, 20);
    starter->addListener(this, 1);
    starter->addListener(this, 15);
    starter->addListener(this, 13);
    starter->addListener(this, 14);
    m_telephony = CTelephonyPresCtrl::getInstance(sTelephonyPresCtrl);
    m_timer = new CHBTimer(this);
    return 0;
}

void CDomainPhone::setNotification()
{
    CHBTrace t(&tiSetNotification);
    if (!m_registered) {
        t.info(sRegister);
        m_registered = 1;
        if (m_timer)
            m_timer->start(1500, 1);
    }
    m_telephony->registerAttribute(0xc0000000, owner ? &owner->phoneListener : 0);
}

void CDomainPhone::processTimerEvent(const CSGEvent &event)
{
    CHBTrace t(&tiProcessTimerEvent);
    if (!m_timer)
        return;
    if (*event.timer == *m_timer) {
        m_timer->stop();
        t.info(sSignal);
        owner->domainRequester()->setPhoneState(4);
    }
}
