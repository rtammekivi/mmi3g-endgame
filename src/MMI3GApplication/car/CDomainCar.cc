/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CDomainC2Ev=0x088de8a0 _ZN7CDomainD2Ev=0x088de804 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZTV10CDomainCar=0x096af3fc _ZN10CDomainCarD1Ev=0x088e8b0c _ZN10CDomainCarD0Ev=0x088e8a80 _ZN10CDomainCarC1Ev=0x088e8b88 _ZN12CEventClientC2Ev=0x0808581c _ZN12CEventClientD2Ev=0x080857fc _ZN8CHBTimerC1EP12CEventClient=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 */
#include "CDomains.h"

extern const CHBTraceInfo tiGetInstance __asm__("d_09d024bc");
extern const CHBTraceInfo tiConstruct __asm__("d_09d024b0");
extern const CHBTraceInfo tiProcessTimerEvent __asm__("d_09d024a4");
extern const CHBTraceInfo tiSetNotification __asm__("d_09d02498");
extern const CHBTraceInfo tiDeleteThis __asm__("d_09d0248c");
extern const char sRegister[] __asm__("s_096af450");
extern const char sSignal[] __asm__("s_096af47c");
extern const char s_lock __asm__("d_09d02484");
extern CDomainCar *s_instance __asm__("d_09a502f8");

CDomainCar::CDomainCar() : m_registered(0), m_timer(0)
{
}

CDomainCar::~CDomainCar()
{
    m_registered = 0;
    m_timer->stop();
    delete m_timer;
    m_timer = 0;
}

CDomainCar *CDomainCar::getInstance()
{
    CHBTrace t(&tiGetInstance);
    CHBLockGuard guard(&s_lock);
    if (!s_instance) {
        s_instance = new CDomainCar;
        hbAtExit(DeleteThis);
    }
    return s_instance;
}

void CDomainCar::DeleteThis()
{
    CHBTrace t(&tiDeleteThis);
    delete s_instance;
}

int CDomainCar::construct(SDomainOwner *newOwner, int newId)
{
    CHBTrace t(&tiConstruct);
    owner = newOwner;
    id = newId;
    ids.clear();
    packages.clear();
    m_timer = new CHBTimer(this);
    return 0;
}

void CDomainCar::setNotification()
{
    CHBTrace t(&tiSetNotification);
    if (!m_registered) {
        t.info(sRegister);
        m_registered = 1;
        t.info(sSignal);
        owner->domainRequester()->setCarState(4);
    }
}

void CDomainCar::processTimerEvent(const CSGEvent &event)
{
    CHBTrace t(&tiProcessTimerEvent);
    if (!m_timer)
        return;
    if (*event.timer == *m_timer) {
        m_timer->stop();
        t.info(sSignal);
        owner->domainRequester()->setCarState(4);
    }
}
